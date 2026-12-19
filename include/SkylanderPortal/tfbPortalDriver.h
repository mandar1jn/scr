#pragma once
#include "stdarg.h"

#define PORTAL_MAX_TAGS 0x10

class tfbPortalDebug;
class tfbPortalDriver_V2;

class tfbRfidTag {
    enum IoState {
        kIoStateIdle = 0x0,
        kIoStateReadPending = 0x1,
        kIoStateWritePending = 0x2,
        kIoStateError = 0x3
    };

  public:
    enum Presence {
        kNotPresent = 0x0,
        kPresent = 0x1,
        kJustDeparted = 0x2,
        kJustArrived = 0x3,
    };

    tfbRfidTag();
    ~tfbRfidTag();
    bool shouldEncryptBlock(unsigned int block) const;
    bool canEncryptBlock(unsigned int block) const;
    bool isBlockCached(unsigned int block) const;
    void setBlockCached(unsigned int block, bool cached);
    bool areBlocksCached(unsigned int start, unsigned int count) const;
    void setBlocksCached(unsigned int start, unsigned int count, bool cached);
    unsigned char* getCachedMemory(unsigned int blockOffset, unsigned int blockCount, bool includeSectorKeyBlocks) const;
    static bool isAccessControlBlock(unsigned int blockIndex);
    Presence getPresence() const;
    bool isPresent() const;
    bool getPendingWrite(unsigned int& blockOffset, unsigned int& blockCount, void* blockData, unsigned int maxBlocks);
    void writeVerified(unsigned int blockIndex, unsigned int blockCount, const void* blockData);
    bool getPendingRead(unsigned int& blockOffset, unsigned int& blockCount);
    void dataRead(unsigned int blockIndex, unsigned int blockCount, const void* blockData);
    bool isBusy() const;
    bool isError() const;
    bool readWrite(unsigned int offset, void* data, unsigned int size, bool write);
    bool read(unsigned int offset, unsigned int size, int priority);
    bool write(unsigned int offset, const void* data, unsigned int size);
    void update();
    void forceReset();
    bool getAwaitingDeparture();
    void presenceEvent(Presence s);
    void clear();
    bool isFactoryZero(unsigned int block) const;
    void checkIfBlockIsZero(unsigned int block, const unsigned char* blockData);
    void setDebugObject(tfbPortalDebug* aDebug);

  public:
    bool _interruptFlag;
    bool _awaitingDeparture;
    Presence _presence;
    bool _present;
    bool _tagChange;
    IoState _ioState;
    unsigned int _ioBlockOffset;
    unsigned int _ioBlockCount;
    void* _ioBlockData;
    int _ioPriority;
    bool _rawIo;
    unsigned char _blockCached[8];
    unsigned char _blockIsZero[8];
    unsigned char* _tagData;
    tfbPortalDebug* _debug;

  public:
    tfbPortalDriver_V2* _portalDriver;
};

enum Platform {
    kPlatformUnknown = 0x0,
    kPlatformWii = 0x1,
    kPlatformWiiU = 0x2,
    kPlatformXBox360 = 0x3,
    kPlatformXBoxOne = 0x4,
    kPlatformPS3 = 0x5,
    kPlatformPS4 = 0x6,
    kPlatformPC = 0x7,
    kPlatform3DS = 0x8,
    kPlatformAspen = 0x9,
    kPlatformAndroid = 0xA
};

enum BatteryStatus {
    kBatteryStatusGreen = 0x0,
    kBatteryStatusYellow = 0x1,
    kBatteryStatusRed = 0x2
};

class tfbPortalDriver_V2 {
    class Configuration {
      public:
        unsigned int sIdleTimeout;
        unsigned int msStatusPollPeriod;
        unsigned int msBatteryTestDuration;
        unsigned int msWirelessDisconnectTolerance;
        unsigned int msLEDSettleTime;
        unsigned int msResponseTimeout;
        unsigned int msWriteVerifyDelay;
        bool sendExtraColorCommands;
        unsigned int msCommandDelay;
        bool delayAfterCommands;
    };

  public:
    tfbPortalDriver_V2();
    virtual ~tfbPortalDriver_V2();
    unsigned int lerpRGBf(unsigned int color1, unsigned int color2, float t);
    tfbRfidTag* getTag(unsigned int index) const;
    tfbRfidTag* getTag(unsigned int index);
    void setAntennaEnable(bool state);
    unsigned int getFirmwareVersion() const;
    static Platform getPlatform();
    static unsigned int getMemorySizeRequired(unsigned int maxNumberTags);
    static void setMemory(void* aMemoryPointer, unsigned int aMemorySize);
    void* getBuffer();
    static void putBuffer(void* aBuffer);
    void getColor(unsigned int led, unsigned char& r, unsigned char& g, unsigned char& b) const;
    void setColor(unsigned int led, unsigned char r, unsigned char g, unsigned char b);
    void setColorSlideTime(unsigned int duration);
    float getBatteryRemainingRaw() const;
    BatteryStatus getBatteryStatus() const;
    void getConfiguration(Configuration& configOut) const;
    void setConfiguration(const Configuration& configIn);
    virtual void reset(bool connect);
    void mandatoryResponse(int newState, int timeoutState, unsigned int msTimeout);
    void mandatoryResponse(int newState, int timeoutState);
    void resetTimeout();
    void activityTickle();
    void resyncPortalState();
    void update(float delta);
    void connected(int state);
    void reportIn(const void* buffer, unsigned int size);
    virtual void internalReportIn(const void* buffer, unsigned int size);
    unsigned int oldColorCommand(unsigned int led, unsigned char* outBuffer, unsigned int color);
    unsigned int newColorCommand(unsigned int led, unsigned char* outBuffer, unsigned int color);
    unsigned int colorCommand(unsigned int led, unsigned char* outBuffer, unsigned int color);
    unsigned int startAutoColorCycleCommand(unsigned char* outBuffer);
    unsigned int stopAutoColorCycleCommand(unsigned int led, unsigned char* outBuffer, unsigned int color);
    unsigned int colorSlideCommand(unsigned int led, unsigned char* outBuffer, unsigned int color);
    unsigned int desiredColorCommand(unsigned char* outBuffer);
    unsigned int reportOut(void* buffer, unsigned int size);
    bool hasWorkToDo();
    virtual unsigned int internalReportOut(void* buffer, unsigned int size);
    unsigned int checkForReads(unsigned char* outBuffer);
    void setWriteVerifyDelay();

  private:
    static Platform _platform;
    static void* _bufferList;
    static void* _memory;

    Configuration _config;
    unsigned int _usWriteVerifyDelay;
    int _state;
    int _ioTagIndex;
    int _ioTagBlock;
    unsigned int _usCommandTime;
    unsigned int _usPowerTickle;
    unsigned int _usIdleTime;
    unsigned int _usCommandElapsedTime;
    int _consecutiveTimeoutCount;
    int _timeoutState;
    unsigned int _usStatusTime;
    unsigned int _lastStatus;
    unsigned int _usMinLEDSettleInterval;
    unsigned int _usMinColorSlideSettleInterval;
    int _lastStatusSerial;
    bool _checkBattery;
    bool _LEDwait;
    unsigned long _uslMillisecondTimer;
    int _connectionState;
    unsigned int _usConnectionTime;
    unsigned int _usZResonseTimeout;
    bool _antennaEnable;
    bool _antennaState;
    bool _audioEnable;
    bool _audioState;
    unsigned char _batteryRemaining;
    BatteryStatus _batteryStatus;
    unsigned int _usLEDSettleTime;
    unsigned int _usColorSlideSettleTime;
    unsigned int _desiredColor[3];
    unsigned int _lastColor[3];
    unsigned int _autoColorCycle;
    unsigned int _autoColor[3];
    unsigned int _autoColorInternal;
    unsigned int _activeColorSlide[3];
    unsigned int _usAutoCycleTime;
    unsigned int _usLastAutoTime[3];
    unsigned int _colorSlideTime;
    unsigned int _firmwareVersion;
    unsigned char _address[6];
    unsigned char _colorCommand[3];
    unsigned char _audioModulationEnable;
    unsigned int _audioVolumeLevel;
    bool _audioSettingChanged;
    tfbRfidTag _tags[PORTAL_MAX_TAGS];
    tfbPortalDebug* _debug;
    unsigned long _departureTimes[PORTAL_MAX_TAGS];
    bool _delayedDepartureSent[PORTAL_MAX_TAGS];
};

class tfbPortalDebug {
  public:
    virtual ~tfbPortalDebug();
    virtual void print(const char* str, ...);
    virtual void important_print(const char* str, ...);
    virtual void vprint(const char* str, va_list args);
    virtual void dump(const void* inputBuffer, int size);
    virtual void error(const char* str, ...);
    virtual void warning(const char* str, ...);
    virtual void event(int, int, const void*);
    virtual void internal_vprint(const char* str, va_list args, bool important);
    virtual void do_vprint(const char* str, va_list args, bool important) const;
    virtual void report(const char* type, const char* str, va_list args);
};
