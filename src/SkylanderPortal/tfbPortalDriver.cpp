#include "tfbPortalDriver.h"
#include "tfbPortalAlgorithms.h"

namespace {
    unsigned int kMinimumPortalFirmwareRevision = 0x11F;
    unsigned int kAudioLEDFirmwareVersion = 0x205;
    unsigned int kPFMMinimumPortalVersion = 0x212;
    unsigned int kCorrectedSlideColorPortalVersion = 0x218;

    bool isStatusState(int state)
    {
        return state % 0x10;
    }
    
    bool isSoftTimeoutFailureState(int state)
    {
        switch(state)
		{
			case 0x15:
				return true;
			default:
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

unsigned int tfbPortalDriver_V2::lerpRGBf(unsigned int color1, unsigned int color2, float t)
{
	unsigned int out;
	unsigned char c1, c2;

	return out;
}

void tfbPortalDebug::print(const char* str, ...)
{
	{
		// va_list args[1];
	}
}

void tfbPortalDebug::important_print(const char* str, ...)
{
	{
		// va_list args[1];
	}
}

bool tfbRfidTag::shouldEncryptBlock(unsigned int block) const
{
	return tfbPortalAlgorithms_ShouldEncryptBlock(block);
}

bool tfbRfidTag::canEncryptBlock(unsigned int block) const
{
	return this->shouldEncryptBlock(block) && !this->areBlocksCached(0, 2);
}

bool tfbRfidTag::isBlockCached(unsigned int block) const
{
	return (1 << (block % 8)) & this->_blockCached[block / 8];
}

void tfbRfidTag::setBlockCached(unsigned int block, bool cached)
{
	if(cached)
	{
		this->_blockCached[block / 8] |= (1 << (block % 8));
	}
	else {
		this->_blockCached[block / 8] &= !(1 << (block % 8));
	}
}

bool tfbRfidTag::areBlocksCached(unsigned int start, unsigned int count) const
{
	int end = start + count;

	for(int i = start; i < end; i++)
	{
		if(!this->isBlockCached(i))
			return false;
	}

	return true;
}
