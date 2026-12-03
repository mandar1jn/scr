#pragma once

class tfbPortalDebug {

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

class tfbPortalDriver_V2 {
private:
    static Platform _platform;
    static void* _bufferList;
    static void* _memory;

public:
    lerpRGBf(unsigned int color1, unsigned int color2, float t);
};

class tfbRfidTag : public tfbPortalDebug  {

};
