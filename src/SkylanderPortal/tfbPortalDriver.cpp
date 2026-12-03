#include "tfbPortalDriver.h"

namespace {
    unsigned int kMinimumPortalFirmwareRevision = 0x11F;
    unsigned int kAudioLEDFirmwareVersion = 0x205;
    unsigned int kPFMMinimumPortalVersion = 0x212;
    unsigned int kCorrectedSlideColorPortalVersion = 0x218;

    bool isStatusState(int state)
    {
        return state >> 0x1F;
    }
    
    bool isSoftTimeoutFailureState(int state)
    {
        if(state == 0x15)
            return true;
        else {
            return false;
        }
    }
}

Platform tfbPortalDriver_V2::_platform;
void* tfbPortalDriver_V2::_bufferList;
void* tfbPortalDriver_V2::_memory;

#define COLOR(r, g, b) (r << 0x10) | (g << 0x8) | b

static const unsigned int autoColorTable[0x18] = {
    COLOR(0, 0xFF, 0xFF),
    COLOR(0, 0xFF, 0),
    COLOR(0xFF, 0xFF, 0),
    COLOR(0xFF, 0, 0),
    COLOR(0xFF, 0, 0xFF),
    COLOR(0, 0, 0xFF),
    COLOR(0, 0xFF, 0xFF),
    COLOR(0xFF, 0, 0),
    COLOR(0xFF, 0xFF, 0),
    COLOR(0, 0, 0xFF),
    COLOR(0xFF, 0, 0xFF),
    COLOR(0, 0xFF, 0),
    COLOR(0, 0xFF, 0xFF),
    COLOR(0, 0xFF, 0),
    COLOR(0xFF, 0, 0xFF),
    COLOR(0, 0, 0xFF),
    COLOR(0xFF, 0xFF, 0),
    COLOR(0xFF, 0, 0),
    COLOR(0, 0xFF, 0xFF),
    COLOR(0, 0, 0xFF),
    COLOR(0xFF, 0, 0xFF),
    COLOR(0xFF, 0, 0),
    COLOR(0xFF, 0xFF, 0),
    COLOR(0, 0xFF, 0),
};
