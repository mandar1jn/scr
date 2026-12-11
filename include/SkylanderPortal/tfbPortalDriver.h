#pragma once

class tfbPortalDebug {
public:
	void print(const char* str, ...);
	void important_print(const char* str, ...);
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
    kPlatformAndroid = 0xa
};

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

class tfbPortalDriver_V2 {
private:
    static Platform _platform;
    static void* _bufferList;
    static void* _memory;
	Configuration _config;

public:
    unsigned int lerpRGBf(unsigned int color1, unsigned int color2, float t);
};

enum Precense {
	kNotPresent = 0x0,
	kPresent = 0x1,
	kJustDeparted = 0x2,
	kJustArrived = 0x3,
};

enum IoState
{
    kIoStateIdle = 0x0,
    kIoStateReadPending = 0x1,
    kIoStateWritePending = 0x2,
    kIoStateError = 0x3
};

class tfbRfidTag : public tfbPortalDebug  {
public:
	bool shouldEncryptBlock(unsigned int block) const;
	bool canEncryptBlock(unsigned int block) const;
	bool isBlockCached(unsigned int block) const;
	void setBlockCached(unsigned int block, bool cached);
	bool areBlocksCached(unsigned int start, unsigned int count) const;

private:
	bool _interruptFlag;
	bool _awaitingDeparture;
	Precense _precense;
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
	unsigned char* tagData;
	tfbPortalDebug* _debug;
	tfbPortalDriver_V2* _portalDriver;
};
