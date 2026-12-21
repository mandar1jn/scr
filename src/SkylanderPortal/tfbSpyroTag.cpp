#include "tfbSpyroTag.h"

#include "tfbPortalAlgorithms.h"
#include "tfbPortalDriver.h"

#include <string.h>

namespace {
    const unsigned char kFullAccessControlBytes[4] = { 0xFF, 0x07, 0x80, 0x69 };
    const unsigned char kDataReadOnlyAccessControlBytes[4] = { 0x0F, 0x0F, 0x0F, 0x69 };
    const unsigned char kDataReadWriteAccessControlBytes[4] = { 0x7F, 0x0F, 0x08, 0x69 };
    bool shouldReadOrWriteBlock(int blockIndex) {
        if (tfbRfidTag::isAccessControlBlock(blockIndex))
            return true;
        if (blockIndex >= 0 && blockIndex < 2)
            return true;
        if (blockIndex == 2 || blockIndex == 6)
            return true;
        if (blockIndex >= 0x24) {
            if (blockIndex <= 0x32) {
                return true;
            }
        } else if (blockIndex >= 8 && blockIndex <= 0x16) {
            return true;
        }
        return false;
    }

    bool isValidSectorKeyBlock(const unsigned char* blockMem, unsigned int blockIndex) {
        if (tfbRfidTag::isAccessControlBlock(blockIndex)) {
            unsigned char* reference =
              (unsigned char*)((blockIndex == 3) ? kDataReadOnlyAccessControlBytes : kDataReadWriteAccessControlBytes);

            if (memcmp(&blockMem[6], reference, 4) == 0) {
                return true;
            }

            if (blockIndex == 3 && memcmp(&blockMem[6], kFullAccessControlBytes, 4) == 0) {
                return true;
            }
        }

        return false;
    }

    int tagReadPriority(int aPriority) {
        return 8 - aPriority;
    }
}
static unsigned int sMagicMomentRangeListLength;
static unsigned int sRemainingDataRangeListLength;
static BlockRange sMagicMomentRangeList[16];
static BlockRange sRemainingDataRangeList[16];
tfbSpyroTag* tfbSpyroTag::_spyroTags[16];
bool tfbSpyroTag::_spyroTagsInitialized;
tfbSpyroTag::Configuration tfbSpyroTag::_configuration;

void setupRangeLists() {
    sMagicMomentRangeListLength = 0;
    sRemainingDataRangeListLength = 0;

    for (int region = 0; region < tfbSpyroTag::getDataRegionCount(); region++) {
        unsigned char start = tfbSpyroTag::_dataRegions[region].blockBaseRaw;
        unsigned char sectorOffset = start & 3;
        unsigned char length = tfbSpyroTag::_dataRegions[region].magicMomentBlockCount;
        unsigned int range = sMagicMomentRangeListLength;

        while (length) {
            sMagicMomentRangeList[range].mStart = start;
            unsigned char rangeLength = length;

            if (length + sectorOffset > 3) {
                rangeLength = 3 - sectorOffset;
            }
            sMagicMomentRangeList[range].mLength = rangeLength;
            length -= rangeLength;
            start += rangeLength + 1;
            sectorOffset = 0;
            range++;
        }

        sMagicMomentRangeListLength = range;
        start = tfbSpyroTag::_dataRegions[region].blockBaseRaw + tfbSpyroTag::_dataRegions[region].magicMomentBlockCountRaw;
        sectorOffset = start & 3;
        length = tfbSpyroTag::_dataRegions[region].remainingBlockCount;
        range = sRemainingDataRangeListLength;

        while (length) {
            sRemainingDataRangeList[range].mStart = start;
            unsigned char rangeLength = length;

            if (length + sectorOffset > 3) {
                rangeLength = 3 - sectorOffset;
            }
            sRemainingDataRangeList[range].mLength = rangeLength;
            length -= rangeLength;
            start += rangeLength + 1;
            sectorOffset = 0;
            range++;
        }

        sRemainingDataRangeListLength = range;
    }
}

bool tfbSpyroTag::getChecksumInfo(tfbSpyroTag::DataType type, int regionIndex, unsigned int& checksumOffset,
  unsigned int& dataOffset, unsigned int& dataLength) {
    switch (type) {
        case kDataTypeTagHeader:
            checksumOffset = 30;
            dataOffset = 0;
            dataLength = 30;
            break;
        case kDataTypeAreaHeader:
            checksumOffset = 14;
            dataOffset = 16 * tfbSpyroTag::_dataRegions[regionIndex].blockBaseRaw;
            dataLength = 16;
            break;
        case kDataTypeMagicMoment:
            if (regionIndex != 0) {
                return false;
            }
            checksumOffset = 12;
            dataOffset = 16;
            dataLength = 64;
            break;
        case kDataTypeRemainingData:
            if (regionIndex == 0) {
                checksumOffset = 10;
                dataOffset = 80;
                dataLength = 64;
            } else {
                checksumOffset = 0;
                dataOffset = 16 * tfbSpyroTag::_dataRegions[regionIndex].blockBaseRaw;
                dataLength = 16 *
                  (tfbSpyroTag::_dataRegions[regionIndex].magicMomentBlockCountRaw +
                    tfbSpyroTag::_dataRegions[regionIndex].remainingBlockCountRaw);
            }
            break;
        default:
            return false;
    }

    return true;
}

bool tfbSpyroTag::computeChecksum(tfbSpyroTag::DataType type, int regionIndex, const void* memoryIn, unsigned short& checksum) {
    unsigned int checksumOffset, dataOffset, dataLength;
    if (!getChecksumInfo(type, regionIndex, checksumOffset, dataOffset, dataLength)) {
        return false;
    }
    unsigned char* memory = (unsigned char*)memoryIn;
    if (regionIndex > 0) {
        type = kDataTypeDataRegion2;
    }

    switch (type) {
        case kDataTypeTagHeader:
            checksum = computeTagHeaderChecksum(*(const tfbSpyroTag_TagHeader*)&memory[dataOffset]);
            break;
        case kDataTypeAreaHeader:
            checksum = computeAreaHeaderChecksum(*(const tfbSpyroTag_DataAreaHeader*)&memory[dataOffset]);
            break;
        case kDataTypeMagicMoment:
        case kDataTypeRemainingData: {
            unsigned int blockOffset = dataOffset / 0x10;
            unsigned int blockCount = dataLength / 0x10;
            memory += dataOffset;
            checksum = -1;

            for (unsigned int i = 0; i < blockOffset + blockCount; i++, memory += 0x10) {
                if (!tfbRfidTag::isAccessControlBlock(i + 8)) {
                    for (unsigned int j = 0; j < 0x10; j++) {
                        checksum = tfbPortalAlgorithms_UpdateCcittCrc16(checksum, memory[j] & 0xFF);
                    }
                }
            }
            if (type == kDataTypeRemainingData) {
                for (unsigned int i = blockOffset + blockCount; i < 0x1C; i++) {
                    if (!tfbRfidTag::isAccessControlBlock(i + 8)) {
                        for (unsigned int j = 0; j < 0x10; j++) {
                            checksum = tfbPortalAlgorithms_UpdateCcittCrc16(checksum, 0);
                        }
                    }
                }
            }
        } break;
        case kDataTypeDataRegion2:
            checksum = computeDataRegionChecksum(regionIndex, &memory[dataOffset]);
            break;
        default:
            break;
    }

    return true;
}

bool tfbSpyroTag::getBlockRange(tfbSpyroTag::DataType type, int regionIndex, int area, unsigned int& offset,
  unsigned int& count) {
    if (area < 0 || area > 1)
        return false;

    switch (type) {
        case kDataTypeTagHeader:
            break;
        case kDataTypeAreaHeader:
            break;
        case kDataTypeMagicMoment:
        case kDataTypeRemainingData:
            break;
        case kDataTypeDataRegion2:
            break;
        default:
            break;
    }
}

tfbSpyroTag::SaveState tfbSpyroTag::getState() const {
    return this->_saveState;
}

void tfbSpyroTag::setState(tfbSpyroTag::SaveState newState) {
    this->_saveState = newState;
}

bool tfbSpyroTag::isUnreadable(unsigned int block) const {
    return (1 << (block % 8)) & this->_unreadable[block / 8];
}

void tfbSpyroTag::setUnreadable(unsigned int block) {
    this->_unreadable[block / 8] |= (1 << (block % 8));
}

bool tfbSpyroTag::isForceZero(unsigned int block) const {
    return (1 << (block % 8)) & this->_forceZero[block / 8];
}

void tfbSpyroTag::setForceZeroRegion(int regionIndex, int area, bool forceZero) {
    unsigned int blockCount;
    unsigned int block;
}

void tfbSpyroTag::setForceZero(unsigned int block, bool forceZero) {
    if (forceZero) {
        this->_forceZero[block / 8] |= (1 << (block % 8));
    } else {
        this->_forceZero[block / 8] &= ~(1 << (block % 8));
    }
}

bool tfbSpyroTag::isValid(tfbSpyroTag::DataType type, int regionIndex, int area) const {}

bool tfbSpyroTag::setValid(tfbSpyroTag::DataType type, bool valid, int regionIndex, int area) {
    unsigned int bit;
}

bool tfbSpyroTag::isChecked(tfbSpyroTag::DataType type, int regionIndex, int area) const {}

bool tfbSpyroTag::setChecked(tfbSpyroTag::DataType type, bool checked, int regionIndex, int area) {
    unsigned int bit;
}

int tfbSpyroTag::getActiveArea(int regionIndex) const {
    return this->_dataRegionStatus[regionIndex].activeArea;
}

void tfbSpyroTag::setActiveArea(int regionIndex, int area) {
    this->_dataRegionStatus[regionIndex].activeArea = area;
}

unsigned char tfbSpyroTag::getSequence(int regionIndex, int area) {
    void* tagMem;
    unsigned int block;
}

bool tfbSpyroTag::validateChecksum(tfbSpyroTag::DataType type, int regionIndex, int area) {
    unsigned int dataOffset, dataLength;
    unsigned int memOffset;
    unsigned char* tagMem;
    unsigned short computedChecksum;
    unsigned short storedChecksum;
}

bool tfbSpyroTag::isBlockAllZeros(unsigned int block, int area) {
    unsigned char* mem;
}

void tfbSpyroTag::loadImmediate() {
    unsigned int blockOffset;
    unsigned int blockCount;
    int regionIndex;
    bool ready;
    { unsigned int copied; }
    { unsigned int copied; }
    { bool uncertain; }
    { unsigned char* tagMem; }
    { unsigned char* tagMem; }
    { unsigned char* tagMem; }
}

bool tfbSpyroTag::prepareDataAreaHeader(void* areaMem, unsigned char areaSequence) {
    tfbSpyroTag_MagicMomentData* mmd;
    unsigned char mask;
    tfbSpyroTag_RemainingData* rd;
    tfbSpyroTag_DataAreaHeader* dah;
    unsigned short magicMomentChecksum;
    unsigned short areaChecksum;
    unsigned short headerChecksum;
    unsigned char buf[16];
    unsigned char* tagHeader;
    unsigned int block;
    unsigned char t;
    { int i; }
    { unsigned int c; }
}

bool tfbSpyroTag::prepareRegion(int regionIndex, void* areaMemory, unsigned char areaSequence) {}

bool tfbSpyroTag::shouldWriteRegion(int regionIndex) const {}

void tfbSpyroTag::propagateReset(int startingRegion) {}

void tfbSpyroTag::markAreaForReset(int regionIndex, int areaIndex) {}

void tfbSpyroTag::clearAreaForReset(int regionIndex, int areaIndex) {}

unsigned int tfbSpyroTag::copyBlocks(unsigned char* saveMem, unsigned int saveSize, unsigned int blockOffset,
  unsigned int blockCount) {}

bool tfbSpyroTag::requestIO(unsigned int offset, const void* memory, unsigned int size) {}

int tfbSpyroTag::writeBlocks(const unsigned char* srcMem, const unsigned char* tagMem, unsigned int tagBlockOffset,
  unsigned int& reqBlockOffset, unsigned int& reqBlockCount) {}

int tfbSpyroTag::getBlockReady(unsigned int blockIndex) {}

void tfbSpyroTag::saveSpyroData() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::saveSpyroData_prepareData() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::saveSpyroData_SetWriteRegionData(bool start) {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::saveSpyroData_WriteRegionData() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::saveSpyroData_SetWriteRegionHeaders(bool start) {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::saveSpyroData_WriteRegionHeaders() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::saveSpyroData_Write() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::saveSpyroData_WaitForCompletion() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::saveSpyroData_WriteZeros() {
    return this->resetArea(false);
}

void tfbSpyroTag::setupForNextResetWrite(bool start) {}

void tfbSpyroTag::resetSpyroTag() {}

void tfbSpyroTag::recoverSpyroTag_NextArea(bool start) {}

int tfbSpyroTag::recoverSpytoTag_writeZeroArea() {}

void tfbSpyroTag::recoverSpyroTag() {}

void tfbSpyroTag::saveOwnerId() {}

void tfbSpyroTag::lazyWrite() {}

void tfbSpyroTag::load(tfbSpyroTag::SaveType requestType, void* saveMemory, unsigned int saveSize, unsigned int saveOffset) {}

void tfbSpyroTag::save(tfbSpyroTag::SaveType requestType, const void* saveMemory, unsigned int saveSize, unsigned int saveOffset,
  void* workMemory, unsigned int workSize) {}

void tfbSpyroTag::clearErrors() {
    if (this->getState() >= kSaveStateLoadError) {
        this->setState(kSaveStateInactive);
    }
}

tfbRfidTag::Presence tfbSpyroTag::getPresence() const {
    if (this->_rfidTag != 0x0) {
        return this->_rfidTag->getPresence();
    }
    return tfbRfidTag::kNotPresent;
}

void tfbSpyroTag::update() {}

void tfbSpyroTag::setConfiguration(const tfbSpyroTag::Configuration& configIn) {
    tfbSpyroTag::_configuration = configIn;
}

void tfbSpyroTag::cancelIo() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::prepareIo() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::prepareReadByMask(unsigned char* maskArray, bool readSectorKeyBlocks) {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::prepareRead(unsigned int blockIndex, unsigned int blockCount,
  bool readSectorKeyBlocks) {}

void tfbSpyroTag::resetValidation() {}

void tfbSpyroTag::reset() {
    this->cancelIo();
    this->resetValidation();
}

tfbSpyroTag::tfbSpyroTag() {
    this->resetValidation();
    this->_rfidTag = 0x0;
    this->cancelIo();
    this->_internalState = iState_NoTag;

    if (!_spyroTagsInitialized) {
        unsigned int blockBase = 0;
        unsigned int blockBaseRaw = 0;
        for (int region = 0; region < tfbSpyroTag::getDataRegionCount(); region++) {
            _dataRegions[region].blockBase = blockBase;
            _dataRegions[region].blockBaseRaw = blockBaseRaw;
            this->setDataRegionSizeInternal(region, _dataRegionDefs[region].magicMomentBlockSize,
              _dataRegionDefs[region].remainingDataBlockSize);
            blockBase += _dataRegions[region].magicMomentBlockCount + _dataRegions[region].remainingBlockCount;
            blockBaseRaw += _dataRegions[region].magicMomentBlockCountRaw + _dataRegions[region].remainingBlockCountRaw;
        }
        setupRangeLists();
        memset(_spyroTags, 0, 0x40);
        Configuration config;
        config.autoReadTagLevel = 3;
        this->setConfiguration(config);
        _spyroTagsInitialized = true;
    }

    this->_spyroTagIndex = 0;

    for (int i = 0; i < 0x10; i++) {
        if (_spyroTags[i] == 0) {
            _spyroTags[i] = this;
            this->_spyroTagIndex = i;
            break;
        }
    }
}

tfbSpyroTag::~tfbSpyroTag() {
    _spyroTags[this->_spyroTagIndex] = 0x0;
    if (this->_rfidTag) {
        this->_rfidTag->setDebugObject(0x0);
    }
    this->_rfidTag = 0x0;
}

void tfbSpyroTag::setRfidTag(tfbRfidTag* rfidTag) {
    this->_rfidTag = rfidTag;
    this->_rfidTag->setDebugObject(this);
}

tfbRfidTag* tfbSpyroTag::getRfidTag() const {
    return this->_rfidTag;
}

void tfbSpyroTag::setIoReqBit(unsigned int block) {}

void tfbSpyroTag::clearIoReqBit(unsigned int block) {}

bool tfbSpyroTag::getIoReqBit(unsigned int block) const {}

bool tfbSpyroTag::getNextIoReqBlock(unsigned int& block) {}

unsigned short tfbSpyroTag::computeTagHeaderChecksum(const tfbSpyroTag_TagHeader& rd) {}

unsigned short tfbSpyroTag::computeAreaHeaderChecksum(const tfbSpyroTag_DataAreaHeader& rd) {}

unsigned short tfbSpyroTag::computeMagicMomentChecksum(const tfbSpyroTag_MagicMomentData& rd) {}

unsigned short tfbSpyroTag::computeRemainingDataChecksum(const tfbSpyroTag_RemainingData& rd) {}

unsigned short tfbSpyroTag::computeDataRegionChecksum(int regionIndex, const unsigned char* region) {}

bool tfbSpyroTag::blockIsZero(void* blockData, unsigned int blockIndex, tfbSpyroTag_TagHeader* aHdr) {}

void tfbSpyroTag::TagDataValidator::copyBlocks(unsigned char* dst, unsigned int dstSize, unsigned char* tagData,
  unsigned int blockIndex, unsigned int blockCount) {}

void tfbSpyroTag::TagDataValidator::validate(unsigned char* tagData) {}

bool tfbSpyroTag::isShapeshifterPart(kTfbSpyroTag_ToyType toyType) {
    if (toyType >= kTfbSpyroTag_ToyType_Shapeshifter_LEGS && toyType <= kTfbSpyroTag_ToyType_Shapeshifter_Legs_Pirate) {
        return true;
    } else if (toyType >= kTfbSpyroTag_ToyType_Shapeshifter_BODY && toyType <= kTfbSpyroTag_ToyType_Shapeshifter_Body_Pirate) {
        return true;
    }

    return false;
}

void tfbSpyroTag::setDataRegionSizeInternal(int regionIndex, unsigned int mmBc, unsigned int rdBc) {}

unsigned int tfbSpyroTag::calculateSaveSize(tfbSpyroTag::SaveType reqType) {}

unsigned int tfbSpyroTag::calculateWorkSize(tfbSpyroTag::SaveType reqtype) {}

void tfbSpyroTag::aggregateRegionStatusBits() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateCheckIo() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateError(tfbSpyroTag::SaveState ss) {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateNoTag() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateNoTag() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateWaitForTagInactive() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateWaitForTagInactive() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateReadTagHeader() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateReadTagHeader() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::processTagHeader() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateReadRegionHeaders(bool start) {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateReadRegionHeaders() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::processRegionHeaders() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::processRegionHeader1() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::processRegionHeaderN() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateReadMagicMoments(bool start) {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateReadMagicMoments() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::processMagicMoments() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateReadRemainingData(bool start) {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateReadRemainingData() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::processRemainingData() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateVerifySecurity() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateVerifySecurity() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::verifySecurity() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateReadRestOfTag() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateReadRestOfTag() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateReadBlock(unsigned int aBlock) {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateReadBlock() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateWrite() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::setInternalStateIdle() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::updateInternalStateIdle() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::resetArea(bool start) {}

int tfbSpyroTag::writeZeroArea() {}

int tfbSpyroTag::writeZeroBlock(unsigned int block) {}

unsigned int tfbSpyroTag::get16(const void* mem) {
    unsigned char* p = (unsigned char*)mem;
    return p[0] & 0xFF | (p[1] & 0xFF) << 8;
}

unsigned int tfbSpyroTag::get32(const void* mem) {
    unsigned char* p = (unsigned char*)mem;
    return p[0] & 0xFF | (p[1] & 0xFF) << 8 | (p[2] & 0xFF) << 16 | (p[3] & 0xFF) << 24;
}

bool tfbSpyroTag::set32(void* mem, unsigned int val) {
    unsigned char* p = (unsigned char*)mem;
    p[0] = val & 0xFF;
    p[1] = (val >> 8) & 0xFF;
    p[2] = (val >> 16) & 0xFF;
    p[3] = (val >> 24) & 0xFF;
    return true;
}

void tfbSpyroTag::do_vprint(const char* str, va_list args, bool important) const {}
