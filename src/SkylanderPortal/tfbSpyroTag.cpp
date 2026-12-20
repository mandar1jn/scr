#include "tfbSpyroTag.h"

namespace {
    const unsigned char kFullAccessControlBytes[4] = { 0xFF, 0x07, 0x80, 0x69 };
    const unsigned char kDataReadOnlyAccessControlBytes[4] = { 0x0F, 0x0F, 0x0F, 0x69 };
    const unsigned char kDataReadWriteAccessControlBytes[4] = { 0x7F, 0x0F, 0x08, 0x69 };
    bool shouldReadOrWriteBlock(int blockIndex) {}
    bool isValidSectorKeyBlock(const unsigned char* blockMem, unsigned int blockIndex) {
        { unsigned char* reference; }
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
    {
        int region;
        {
            unsigned char start;
            unsigned char sectorOffset;
            unsigned char length;
            unsigned int range;
            { unsigned char rangeLength; }
            { unsigned char rangeLength; }
        }
    }
}

bool tfbSpyroTag::getChecksumInfo(tfbSpyroTag::DataType type, int regionIndex, unsigned int& checksumOffset,
  unsigned int& dataOffset, unsigned int& dataLength) {}

bool tfbSpyroTag::computeChecksum(tfbSpyroTag::DataType type, int regionIndex, const void* memoryIn, unsigned short& checksum) {
    unsigned int checksumOffset, dataOffset, dataLength;
    unsigned char* memory;
    {
        unsigned int blockOffset;
        unsigned int blockCount;
        {
            unsigned int i;
            { unsigned int j; }
        }
        {
            unsigned int i;
            { unsigned int j; }
        }
    }
}

bool tfbSpyroTag::getBlockRange(tfbSpyroTag::DataType type, int regionIndex, int area, unsigned int& offset,
  unsigned int& count) {}

tfbSpyroTag::SaveState tfbSpyroTag::getState() const {
    return this->_saveState;
}

void tfbSpyroTag::setState(tfbSpyroTag::SaveState newState) {
    this->_saveState = newState;
}

bool tfbSpyroTag::isUnreadable(unsigned int block) const {}

void tfbSpyroTag::setUnreadable(unsigned int block) {}

bool tfbSpyroTag::isForceZero(unsigned int block) const {}

void tfbSpyroTag::setForceZeroRegion(int regionIndex, int area, bool forceZero) {
    unsigned int blockCount;
    unsigned int block;
}

void tfbSpyroTag::setForceZero(unsigned int block, bool forceZero) {}

bool tfbSpyroTag::isValid(tfbSpyroTag::DataType type, int regionIndex, int area) const {}

bool tfbSpyroTag::setValid(tfbSpyroTag::DataType type, bool valid, int regionIndex, int area) {
    unsigned int bit;
}

bool tfbSpyroTag::isChecked(tfbSpyroTag::DataType type, int regionIndex, int area) const {}

bool tfbSpyroTag::setChecked(tfbSpyroTag::DataType type, bool checked, int regionIndex, int area) {
    unsigned int bit;
}

int tfbSpyroTag::getActiveArea(int regionIndex) const {}

void tfbSpyroTag::setActiveArea(int regionIndex, int area) {}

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

tfbSpyroTag::StateMachineEvent tfbSpyroTag::saveSpyroData_WriteZeros() {}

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

void tfbSpyroTag::clearErrors() {}

tfbRfidTag::Presence tfbSpyroTag::getPresence() const {}

void tfbSpyroTag::update() {}

void tfbSpyroTag::setConfiguration(const tfbSpyroTag::Configuration& configIn) {}

void tfbSpyroTag::cancelIo() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::prepareIo() {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::prepareReadByMask(unsigned char* maskArray, bool readSectorKeyBlocks) {}

tfbSpyroTag::StateMachineEvent tfbSpyroTag::prepareRead(unsigned int blockIndex, unsigned int blockCount,
  bool readSectorKeyBlocks) {}

void tfbSpyroTag::resetValidation() {}

void tfbSpyroTag::reset() {}

tfbSpyroTag::tfbSpyroTag() {}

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

unsigned int tfbSpyroTag::get16(const void* mem) {}

unsigned int tfbSpyroTag::get32(const void* mem) {}

bool tfbSpyroTag::set32(void* mem, unsigned int val) {}

void tfbSpyroTag::do_vprint(const char* str, va_list args, bool important) const {}
