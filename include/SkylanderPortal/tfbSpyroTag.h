#pragma once

#include "tfbPortalDriver.h"

#include <stdarg.h>

class BlockRange {
  public:
    unsigned char mStart;
    unsigned char mLength;
};

class DataRegion {
  public:
    unsigned int blockBase;
    unsigned int blockBaseRaw;
    unsigned int magicMomentBlockCount;
    unsigned int magicMomentBlockCountRaw;
    unsigned int remainingBlockCount;
    unsigned int remainingBlockCountRaw;
};

class DataRegionDef {
  public:
    unsigned int magicMomentBlockSize;
    unsigned int remainingDataBlockSize;
};

class DataRegionStatus {
  public:
    unsigned int checked;
    unsigned int valid;
    int activeArea;
    bool skipWrite;
    bool needsReset[2];
};

enum InternalState {
    iState_Error = 0,
    iState_NoTag = 1,
    iState_WaitForTagInactive = 2,
    iState_ReadTagHeader = 3,
    iState_ReadRegionHeaders = 4,
    iState_ReadMagicMoments = 5,
    iState_ReadRemainingData = 6,
    iState_VerifySecurity = 7,
    iState_ReadRestOfTag = 8,
    iState_ReadBlock = 9,
    iState_Write = 10,
    iState_Idle = 11,
};

class tfbSpyroTag_DataAreaHeader {
  public:
    unsigned char Experience[3];
    unsigned char Money[2];
    unsigned char CumulativeTime[4];
    unsigned char Sequence[1];
    unsigned char AreaChecksum[2];
    unsigned char MagicMomentChecksum[2];
    unsigned char HeaderChecksum[2];
};

class tfbSpyroTag_MagicMomentData : tfbSpyroTag_DataAreaHeader {
  public:
    unsigned char Flags1[3];
    unsigned char PlatformUse[1];
    unsigned char Hat[2];
    unsigned char ResetDetectionFlags[1];
    unsigned char PlatformUse2[1];
    unsigned char OwnerId[8];
    unsigned char Name[30];
    unsigned char Mods[2];
};

class tfbSpyroTag_DateField {
  public:
    unsigned char Minutes;
    unsigned char Hours;
    unsigned char Day;
    unsigned char Month;
    unsigned char YearLSB;
    unsigned char YearMSB;
};

class tfbSpyroTag_RemainingData {
  public:
    tfbSpyroTag_DateField LastSeenTime;
    unsigned char ChallengeLevels[4];
    unsigned char HeroPoints[2];
    unsigned char Diagnostic_BuildYear[1];
    unsigned char Diagnostic_BuildMonth[1];
    unsigned char Diagnostic_BuildDay[1];
    unsigned char OwnerCount[1];
    tfbSpyroTag_DateField BirthTime;
    unsigned char PrEvents[2];
    unsigned char WiiData[4];
    unsigned char X360Data[4];
    unsigned char PlatformUsage[15];
    unsigned char _reserved_1[1];
};

class tfbSpyroTag_DataRegionHeader {
  public:
    unsigned char RegionChecksum[2];
    unsigned char Sequence[1];
    unsigned char _data[12];
    unsigned char HeaderFlags[1];
};

class Data {
  public:
    unsigned char _header_0[3];
    unsigned char Experience2[2];
    unsigned char Hat2[1];
    unsigned char Flags2[2];
    unsigned char Experience3[4];
    unsigned char Hat3[1];
    unsigned char _reserved_0[2];
    unsigned char _header_1[1];
};

class tfbSpyroTag_MagicMomentData2 {
  public:
    tfbSpyroTag_DataRegionHeader Header;
    Data Data;
};

class tfbSpyroTag_RemainingData2 {
  public:
    unsigned char MobileData[4];
    unsigned char Sky2ChallengeLEvels[3];
    unsigned char Trophies[16];
    unsigned char Sky3Trophies[9];
    unsigned char _reserved_0[16];
};

template <typename TMagicMoment, typename TRemainingData>
class tfbSpyroTag_DataRegion {
  public:
    TMagicMoment MagicMoment;
    TRemainingData RemainingData;
};

class tfbSpyroTag_SpyroData {
  public:
    tfbSpyroTag_MagicMomentData MagicMoment;
    tfbSpyroTag_RemainingData Remaining;
    tfbSpyroTag_DataRegion<tfbSpyroTag_MagicMomentData2, tfbSpyroTag_RemainingData2> Region2;
};

class tfbSpyroTag_OwnerId {
  public:
    unsigned char IdType[1];
    unsigned char OwnerId[8];
};

class tfbSpyroTag_TagHeader {
  public:
    unsigned char SerialNumber[4];
    unsigned char _reserved_0[12];
    unsigned char ToyType[3];
    unsigned char FranchiseId[1];
    unsigned char TradingCardId[8];
    unsigned char SubType[2];
    unsigned char TagChecksum[2];
};

class tfbSpyroTag_MagicMomentAll {
  public:
    tfbSpyroTag_MagicMomentData MagicMoment;
    tfbSpyroTag_MagicMomentData2 MagicMoment2;
};

class tfbSpyroTag_RemainingDataAll {
  public:
    tfbSpyroTag_RemainingData Remaining;
    tfbSpyroTag_RemainingData2 Remaining2;
};

enum kTfbSpyroTag_ToyType {
};

class tfbSpyroTag : tfbPortalDebug {
  public:
    class Configuration {
        int autoReadTagLevel;
    };
    enum DataType {
        kDataTypeTagHeader = 0,
        kDataTypeAreaHeader = 1,
        kDataTypeMagicMoment = 2,
        kDataTypeRemainingData = 3,
        kDataTypeMagicMoment2 = 4,
        kDataTypeRemainingData2 = 5,
        kDataTypeDataRegion2 = 6,
    };
    enum SaveState {
        kSaveStateInactive = 0,
        kSaveStateLoad = 1,
        kSaveStateSave = 2,
        kSaveStateActive = 3,
        kSaveStateLoadError = 4,
        kSaveStateSaveError = 5,
        kSaveStateInactkSaveStateBadParamErrorive = 6,
        kSaveStateGeneralError = 7,
        kSaveStateChecksumError = 8,
        kSaveStateNotReadyError = 9,
    };
    enum SaveType {
        kSaveTypeTagHeader = 0,
        kSaveTypeMagicMoment = 1,
        kSaveTypeRemainingData = 2,
        kSaveTypeRaw = 3,
        kSaveTypeSpyroData = 4,
        kSaveTypeSpyroReset = 5,
        kSaveTypeSpyroFormat = 6,
        kSaveTypeSpyroPermify = 7,
        kSaveTypeVerifySecurity = 8,
        kSaveTypeSpecialFeature = 9,
        kSaveTypePR_Event = 10,
        kSaveTypeRecover = 11,
        kSaveTypeOwnerId = 12,
    };
    enum StateMachineEvent {
        smeContinue = 0,
        smeComplete = 1,
        smeError = 2,
    };
    class TagDataValidator {
      public:
        int mNumberOfRegions;
        unsigned int mTagStatus;
        unsigned int mSectorKeyBlocksValid;
        unsigned int mRegionStatus[8];
        unsigned char mBlockIsZero[8];
        unsigned char mRegionBlockBase[8];
        unsigned char mRegionBlockCount[8];

        void copyBlocks(unsigned char* dst, unsigned int dstSize, unsigned char* tagData, unsigned int blockIndex,
          unsigned int blockCount);
        void validate(unsigned char* tagData);
    };

    tfbSpyroTag();
    ~tfbSpyroTag();
    bool getChecksumInfo(DataType type, int regionIndex, unsigned int& checksumOffset, unsigned int& dataOffset,
      unsigned int& dataLength);
    bool computeChecksum(DataType type, int regionIndex, const void* memoryIn, unsigned short& checksum);
    bool getBlockRange(DataType type, int regionIndex, int area, unsigned int& offset, unsigned int& count);
    SaveState getState() const;
    void setState(SaveState newState);
    bool isUnreadable(unsigned int block) const;
    void setUnreadable(unsigned int block);
    bool isForceZero(unsigned int block) const;
    void setForceZeroRegion(int regionIndex, int area, bool forceZero);
    void setForceZero(unsigned int block, bool forceZero);
    bool isValid(DataType type, int regionIndex, int area) const;
    bool setValid(DataType type, bool valid, int regionIndex, int area);
    bool isChecked(DataType type, int regionIndex, int area) const;
    bool setChecked(DataType type, bool checked, int regionIndex, int area);
    int getActiveArea(int regionIndex) const;
    void setActiveArea(int regionIndex, int area);
    unsigned char getSequence(int regionIndex, int area);
    bool validateChecksum(DataType type, int regionIndex, int area);
    bool isBlockAllZeros(unsigned int block, int area);
    void loadImmediate();
    bool prepareDataAreaHeader(void* areaMem, unsigned char areaSequence);
    bool prepareRegion(int regionIndex, void* areaMemory, unsigned char areaSequence);
    bool shouldWriteRegion(int regionIndex) const;
    void propagateReset(int startingRegion);
    void markAreaForReset(int regionIndex, int areaIndex);
    void clearAreaForReset(int regionIndex, int areaIndex);
    unsigned int copyBlocks(unsigned char* saveMem, unsigned int saveSize, unsigned int blockOffset, unsigned int blockCount);
    bool requestIO(unsigned int offset, const void* memory, unsigned int size);
    int writeBlocks(const unsigned char* srcMem, const unsigned char* tagMem, unsigned int tagBlockOffset,
      unsigned int& reqBlockOffset, unsigned int& reqBlockCount);
    int getBlockReady(unsigned int blockIndex);
    void saveSpyroData();
    StateMachineEvent saveSpyroData_prepareData();
    StateMachineEvent saveSpyroData_SetWriteRegionData(bool start);
    StateMachineEvent saveSpyroData_WriteRegionData();
    StateMachineEvent saveSpyroData_SetWriteRegionHeaders(bool start);
    StateMachineEvent saveSpyroData_WriteRegionHeaders();
    StateMachineEvent saveSpyroData_Write();
    StateMachineEvent saveSpyroData_WaitForCompletion();
    StateMachineEvent saveSpyroData_WriteZeros();
    void setupForNextResetWrite(bool start);
    void resetSpyroTag();
    void recoverSpyroTag_NextArea(bool start);
    int recoverSpytoTag_writeZeroArea();
    void recoverSpyroTag();
    void saveOwnerId();
    void lazyWrite();
    void load(SaveType requestType, void* saveMemory, unsigned int saveSize, unsigned int saveOffset);
    void save(SaveType requestType, const void* saveMemory, unsigned int saveSize, unsigned int saveOffset, void* workMemory,
      unsigned int workSize);
    void clearErrors();
    tfbRfidTag::Presence getPresence() const;
    void update();
    static void setConfiguration(const Configuration& configIn);
    void cancelIo();
    StateMachineEvent prepareIo();
    StateMachineEvent prepareReadByMask(unsigned char* maskArray, bool readSectorKeyBlocks);
    StateMachineEvent prepareRead(unsigned int blockIndex, unsigned int blockCount, bool readSectorKeyBlocks);
    void resetValidation();
    void reset();
    void setRfidTag(tfbRfidTag* rfidTag);
    tfbRfidTag* getRfidTag() const;
    void setIoReqBit(unsigned int block);
    void clearIoReqBit(unsigned int block);
    bool getIoReqBit(unsigned int block) const;
    bool getNextIoReqBlock(unsigned int& block);
    unsigned short computeTagHeaderChecksum(const tfbSpyroTag_TagHeader& rd);
    unsigned short computeAreaHeaderChecksum(const tfbSpyroTag_DataAreaHeader& rd);
    unsigned short computeMagicMomentChecksum(const tfbSpyroTag_MagicMomentData& rd);
    unsigned short computeRemainingDataChecksum(const tfbSpyroTag_RemainingData& rd);
    unsigned short computeDataRegionChecksum(int regionIndex, const unsigned char* region);
    bool blockIsZero(void* blockData, unsigned int blockIndex, tfbSpyroTag_TagHeader* aHdr);
    static bool isShapeshifterPart(kTfbSpyroTag_ToyType toyType);
    static void setDataRegionSizeInternal(int regionIndex, unsigned int mmBc, unsigned int rdBc);
    static unsigned int calculateSaveSize(SaveType reqType);
    static unsigned int calculateWorkSize(SaveType reqtype);
    void aggregateRegionStatusBits();
    StateMachineEvent updateCheckIo();
    StateMachineEvent setInternalStateError(SaveState ss);
    StateMachineEvent setInternalStateNoTag();
    StateMachineEvent updateInternalStateNoTag();
    StateMachineEvent setInternalStateWaitForTagInactive();
    StateMachineEvent updateInternalStateWaitForTagInactive();
    StateMachineEvent setInternalStateReadTagHeader();
    StateMachineEvent updateInternalStateReadTagHeader();
    StateMachineEvent processTagHeader();
    StateMachineEvent setInternalStateReadRegionHeaders(bool start);
    StateMachineEvent updateInternalStateReadRegionHeaders();
    StateMachineEvent processRegionHeaders();
    StateMachineEvent processRegionHeader1();
    StateMachineEvent processRegionHeaderN();
    StateMachineEvent setInternalStateReadMagicMoments(bool start);
    StateMachineEvent updateInternalStateReadMagicMoments();
    StateMachineEvent processMagicMoments();
    StateMachineEvent setInternalStateReadRemainingData(bool start);
    StateMachineEvent updateInternalStateReadRemainingData();
    StateMachineEvent processRemainingData();
    StateMachineEvent setInternalStateVerifySecurity();
    StateMachineEvent updateInternalStateVerifySecurity();
    StateMachineEvent verifySecurity();
    StateMachineEvent setInternalStateReadRestOfTag();
    StateMachineEvent updateInternalStateReadRestOfTag();
    StateMachineEvent setInternalStateReadBlock(unsigned int aBlock);
    StateMachineEvent updateInternalStateReadBlock();
    StateMachineEvent updateInternalStateWrite();
    StateMachineEvent setInternalStateIdle();
    StateMachineEvent updateInternalStateIdle();
    StateMachineEvent resetArea(bool start);
    int writeZeroArea();
    int writeZeroBlock(unsigned int block);
    static unsigned int get16(const void* mem);
    static unsigned int get32(const void* mem);
    static bool set32(void* mem, unsigned int val);
    void do_vprint(const char* str, va_list args, bool important) const;

  private:
    static tfbSpyroTag* _spyroTags[];
    static DataRegion _dataRegions[];
    static const DataRegionDef _dataRegionDefs[];
    static bool _spyroTagsInitialized;
    static Configuration _configuration;
    DataRegionStatus _dataRegionStatus[8];
    tfbRfidTag* _rfidTag;
    InternalState _internalState;
    InternalState _nextState;
    int _spyroTagIndex;
    SaveState _saveState;
    SaveType _saveType;
    void* _saveMemory;
    unsigned int _saveOffset;
    unsigned int _saveSize;
    void* workMemory;
    bool _isWrite;
    bool _ioActive;
    bool _sectorKeyBlockIo;
    unsigned int _checkMask;
    unsigned int _validMask;
    int _saveStage;
    int _ioErrors;
    unsigned int _ioReqBlockStart;
    unsigned int _ioReqBlockCount;
    unsigned int _ioReqOffset;
    unsigned int _ioReqSize;
    void* _ioReqMemory;
    int _ioRegion;
    int _ioArea;
    int _needsResetCount;
    int _readPriority;
    unsigned char _unreadable[8];
    unsigned char _ioReqMask[8];
    unsigned char _forceZero[8];
    TagDataValidator _validator;
};
