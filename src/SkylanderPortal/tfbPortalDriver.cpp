#include "tfbPortalDriver.h"

#include "tfbPortalAlgorithms.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace {
    unsigned int kMinimumPortalFirmwareRevision = 0x11F;
    unsigned int kAudioLEDFirmwareVersion = 0x205;
    unsigned int kPFMMinimumPortalVersion = 0x212;
    unsigned int kCorrectedSlideColorPortalVersion = 0x218;

    bool isStatusState(int state) {
        return state >= 0xC;
    }

    bool isSoftTimeoutFailureState(int state) {
        switch (state) {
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

unsigned int tfbPortalDriver_V2::lerpRGBf(unsigned int color1, unsigned int color2, float t) {
    unsigned int out;
    unsigned char c1, c2;

    return out;
}

void tfbPortalDebug::print(const char* str, ...) {
    {
        va_list args;
        va_start(args, str);
        this->internal_vprint(str, args, false);
    }
}

void tfbPortalDebug::important_print(const char* str, ...) {
    {
        va_list args;
        va_start(args, str);
        this->internal_vprint(str, args, true);
    }
}

void tfbPortalDebug::vprint(const char* str, va_list args) {
    this->internal_vprint(str, args, false);
}

void tfbPortalDebug::internal_vprint(const char* str, va_list args, bool important) {
    this->do_vprint(str, args, important);
}

void tfbPortalDebug::dump(const void* inputBuffer, int size) {
    unsigned char* in = (unsigned char*)inputBuffer;

    if (size > 0) {
        char buffer[0x100];
        int offset = 0;
        for (int i = 0; i < size; i++) {
            offset += sprintf(&buffer[offset], " %02x", in[i] & 0xFF);
        }

        sprintf(&buffer[offset], "\n");
        this->print(buffer);
    }
}

void tfbPortalDebug::do_vprint(const char* str, va_list args, bool important) const {
    vprintf(str, args);
}

void tfbPortalDebug::error(const char* str, ...) {
    {
        va_list args;
        va_start(args, str);
        tfbPortalDebug::report("ERROR", str, args);
    }
}

void tfbPortalDebug::warning(const char* str, ...) {
    {
        va_list args;
        va_start(args, str);
        tfbPortalDebug::report("WARNING", str, args);
    }
}

void tfbPortalDebug::report(const char* type, const char* str, va_list args) {
    this->print("[TFB Portal] %s: ", type);
    this->vprint(str, args);
    this->print("\n");
}

void tfbPortalDebug::event(int, int, const void*) {}

tfbPortalDebug::~tfbPortalDebug() {}

tfbRfidTag* tfbPortalDriver_V2::getTag(unsigned int index) const {
    if (index < PORTAL_MAX_TAGS) {
        return (tfbRfidTag*)&this->_tags[index];
    }

    return 0x0;
}

tfbRfidTag* tfbPortalDriver_V2::getTag(unsigned int index) {
    return static_cast<const tfbPortalDriver_V2*>(this)->getTag(index);
}

void tfbPortalDriver_V2::setAntennaEnable(bool state) {
    this->_antennaEnable = state > 0;
}

unsigned int tfbPortalDriver_V2::getFirmwareVersion() const {
    return this->_firmwareVersion;
}

Platform tfbPortalDriver_V2::getPlatform() {
    return tfbPortalDriver_V2::_platform;
}

unsigned int tfbPortalDriver_V2::getMemorySizeRequired(unsigned int maxNumberTags) {
    return maxNumberTags * 1024;
}

void tfbPortalDriver_V2::setMemory(void* aMemoryPointer, unsigned int aMemorySize) {
    unsigned int numberOfBuffers = aMemorySize / 1024;
    tfbPortalDriver_V2::_memory = aMemoryPointer;
    tfbPortalDriver_V2::_bufferList = aMemoryPointer;
    unsigned char* lastBuffer = 0x0;
    unsigned char* buffer = (unsigned char*)aMemoryPointer;

    for (unsigned int i = 0; i < numberOfBuffers; i++, buffer += 0x400) {
        ((void**)buffer)[0] = &buffer[0x400];
        lastBuffer = buffer;
    }

    ((void**)lastBuffer)[0] = 0x0;
}

void* tfbPortalDriver_V2::getBuffer() {
    if (_bufferList != 0x0) {
        void* buffer = _bufferList;
        _bufferList = *(void**)_bufferList;
        return buffer;
    }
    return 0x0;
}

void tfbPortalDriver_V2::putBuffer(void* aBuffer) {
    if (aBuffer != 0x0) {
        ((void**)aBuffer)[0] = _bufferList;
        _bufferList = aBuffer;
    }
}

void tfbPortalDriver_V2::getColor(unsigned int led, unsigned char& r, unsigned char& g, unsigned char& b) const {
    unsigned int color = 0;

    if (led < 3) {
        color = this->_lastColor[led];
    }

    r = (color >> 0x10) & 0xFF;
    g = (color >> 0x8) & 0xFF;
    b = (color >> 0x0) & 0xFF;
}

void tfbPortalDriver_V2::setColor(unsigned int led, unsigned char r, unsigned char g, unsigned char b) {
    if (led < 3) {
        unsigned int color = (r << 0x10) | (g << 0x8) | b;

        if (color != this->_desiredColor[led]) {
            this->_activeColorSlide[led] = 0;
            this->_desiredColor[led] = color;
        }
    }
}

void tfbPortalDriver_V2::setColorSlideTime(unsigned int duration) {
    this->_colorSlideTime = duration;
}

float tfbPortalDriver_V2::getBatteryRemainingRaw() const {
    return this->_batteryRemaining <= 164 ? 0 : ((unsigned int)this->_batteryRemaining - 164) / 91.0F;
}

BatteryStatus tfbPortalDriver_V2::getBatteryStatus() const {
    return this->_batteryStatus;
}

void tfbPortalDriver_V2::getConfiguration(tfbPortalDriver_V2::Configuration& configOut) const {
    configOut = this->_config;
}

void tfbPortalDriver_V2::setConfiguration(const Configuration& configIn) {
    this->_config = configIn;

    if (this->_config.msBatteryTestDuration > 0 && this->_config.msBatteryTestDuration < 400) {
        this->_config.msBatteryTestDuration = 400;
    }

    this->setWriteVerifyDelay();
    if (this->_config.msLEDSettleTime < this->_usMinLEDSettleInterval / 1000) {
        this->_config.msLEDSettleTime = this->_usMinLEDSettleInterval / 1000;
    }

    if (this->_debug) {
        this->_debug->print("[TFB Portal] Config: sIdleTimeout = %u s\n", this->_config.sIdleTimeout);
    }

    if (this->_debug) {
        this->_debug->print("[TFB Portal] Config: msStatusPollPeriod = %u ms\n", this->_config.msStatusPollPeriod);
    }

    if (this->_debug) {
        this->_debug->print("[TFB Portal] Config: msBatteryTestDuration = %u ms\n", this->_config.msBatteryTestDuration);
    }

    if (this->_debug) {
        this->_debug->print("[TFB Portal] Config: msWirelessDisconnectTolerance = %u ms\n",
          this->_config.msWirelessDisconnectTolerance);
    }

    if (this->_debug) {
        this->_debug->print("[TFB Portal] Config: msLEDSettleTime = %u ms\n", this->_config.msLEDSettleTime);
    }

    if (this->_debug) {
        this->_debug->print("[TFB Portal] Config: msResponseTimeout = %u ms\n", this->_config.msResponseTimeout);
    }

    if (this->_debug) {
        this->_debug->print("[TFB Portal] Config: msWriteVerifyDelay = %u ms\n", this->_config.msWriteVerifyDelay);
    }

    if (this->_debug) {
        this->_debug->print("[TFB Portal] Config: sendExtraColorCommands = %d\n", this->_config.sendExtraColorCommands);
    }

    if (this->_debug) {
        this->_debug->print("[TFB Portal] Config: msCommandDelay = %u ms\n", this->_config.msCommandDelay);
    }

    if (this->_debug) {
        this->_debug->print("[TFB Portal] Config: delayAfterCommands = %d\n", this->_config.delayAfterCommands);
    }
}

tfbPortalDriver_V2::tfbPortalDriver_V2() {
    this->_desiredColor[0] = 0;
    this->_desiredColor[1] = 0;
    this->_desiredColor[2] = 0;
    this->_antennaEnable = false;
    this->_lastStatusSerial = -1;
    this->_batteryStatus = kBatteryStatusGreen;
    this->_debug = 0x0;
    this->_firmwareVersion = 0;
    this->_autoColorCycle = 0;

    for (int led = 0; led < 3; led++) {
        this->_activeColorSlide[led] = 0;
    }

    for (int tag = 0; tag < PORTAL_MAX_TAGS; tag++) {
        this->_tags[tag]._portalDriver = this;
    }

    this->_colorSlideTime = 0;
    this->_usMinLEDSettleInterval = 16000;
    this->_usMinColorSlideSettleInterval = 16000;
    this->_colorCommand[0] = 'C';
    this->_colorCommand[1] = 'B';

    Configuration config;
    config.msStatusPollPeriod = 0;
    config.msBatteryTestDuration = 1000;
    config.msWirelessDisconnectTolerance = 2000;
    config.msLEDSettleTime = 40;
    config.msResponseTimeout = 300;
    config.sIdleTimeout = 180;
    config.msWriteVerifyDelay = -1;
    config.sendExtraColorCommands = 1;

    if (_platform == kPlatformXBox360) {
        config.msCommandDelay = 200;
    } else {
        config.msCommandDelay = 0;
    }

    config.delayAfterCommands = 1;
    this->setConfiguration(config);
    this->_audioVolumeLevel = 100;
    this->_audioModulationEnable = 1;
    this->reset(false);
}

tfbPortalDriver_V2::~tfbPortalDriver_V2() {
    this->resyncPortalState();
}

void tfbPortalDriver_V2::reset(bool connect) {
    if (connect) {
        this->_state = 2;
        this->_usCommandElapsedTime = 0;
    } else {
        this->_state = 3;
    }

    this->resetTimeout();
    this->activityTickle();

    this->_timeoutState = 0;
    this->_connectionState = 0;
    this->_usConnectionTime = 0;
    this->_usZResonseTimeout = 0;
    this->_autoColorCycle = 0;
    this->_usAutoCycleTime = 0;

    for (int led = 0; led < 3; led++) {
        this->_usLastAutoTime[led] = 0;
        this->_activeColorSlide[led] = 0;
        this->_lastColor[led] = 0xFFFFFFFF;
    }

    this->_autoColorInternal = 0;
    this->_audioSettingChanged = true;
    this->_antennaState = false;
    this->_checkBattery = true;
    this->_LEDwait = true;
    this->_audioEnable = false;
    this->_audioState = false;
    this->resyncPortalState();
}

void tfbPortalDriver_V2::mandatoryResponse(int newState, int timeoutState, unsigned int msTimeout) {
    if (this->_debug) {
        this->_debug->print("[TFB Portal] mandatory response: old state %d new state %d time-out state %d time out %d ms\n",
          this->_state, newState, timeoutState, msTimeout);
    }

    this->_state = newState;
    this->_timeoutState = timeoutState;
    this->_usCommandTime = msTimeout * 1000;
    this->_usCommandElapsedTime = 0;
}

void tfbPortalDriver_V2::mandatoryResponse(int newState, int timeoutState) {
    this->mandatoryResponse(newState, timeoutState, this->_config.msResponseTimeout);
}

void tfbPortalDriver_V2::resetTimeout() {
    this->_consecutiveTimeoutCount = 0;
    this->_usCommandTime = 0;
}

void tfbPortalDriver_V2::activityTickle() {
    this->_usIdleTime = this->_config.sIdleTimeout * 1000 * 1000;
}

void tfbPortalDriver_V2::resyncPortalState() {
    this->_ioTagIndex = 0;
    this->_ioTagBlock = -1;

    for (int i = 0; i < PORTAL_MAX_TAGS; i++) {
        this->_tags[i].presenceEvent(tfbRfidTag::kJustDeparted);
    }

    this->_usPowerTickle = 0;
    this->_usStatusTime = 0;
    this->_usLEDSettleTime = 0;
    this->_usColorSlideSettleTime = 0;
    this->_batteryRemaining = 0xFF;
    this->_lastStatus = 0;
    this->_audioSettingChanged = true;
}

// TODO: find a header for this
inline unsigned int min(unsigned int a, unsigned int b) {
    return (a < b) ? a : b;
}

void tfbPortalDriver_V2::update(float delta) {
    unsigned int usDelta = delta * 1000000;

    this->_usPowerTickle -= min(usDelta, this->_usPowerTickle);
    this->_usIdleTime -= min(usDelta, this->_usIdleTime);
    this->_usStatusTime -= min(usDelta, this->_usStatusTime);
    this->_usConnectionTime -= min(usDelta, this->_usConnectionTime);
    this->_usZResonseTimeout -= min(usDelta, this->_usZResonseTimeout);
    this->_usLEDSettleTime -= min(usDelta, this->_usLEDSettleTime);
    this->_usColorSlideSettleTime -= min(usDelta, this->_usColorSlideSettleTime);

    this->_usCommandElapsedTime += usDelta;
    this->_usAutoCycleTime += usDelta;

    switch (this->_connectionState) {
        case 1:
            if (this->_usConnectionTime == 0) {
                this->connected(0);
                this->resyncPortalState();
                this->mandatoryResponse(1, 3, 1000);
            } else if (this->_usZResonseTimeout == 0) {
                this->connected(2);
            }
    }

    if (this->_usCommandTime) {
        int oldState;
        if (usDelta >= this->_usCommandTime) {
            oldState = this->_state;
            this->_state = this->_timeoutState;
            if (this->_debug) {
                this->_debug->warning("Response timeout.");
            }
            if (isSoftTimeoutFailureState(oldState)) {
                this->resetTimeout();
            } else {
                this->_usCommandTime = 0;
                if (++this->_consecutiveTimeoutCount >= 3) {
                    if (this->_debug) {
                        this->_debug->warning("Restarting command protocol.");
                    }
                    this->_state = 3;
                }
            }
        }
        this->_usCommandTime -= usDelta;
    }

    for (int i = 0; i < PORTAL_MAX_TAGS; i++) {
        this->_tags[i].update();
    }
}

void tfbPortalDriver_V2::connected(int state) {
    static bool printed;

    if (!printed || this->_connectionState != state) {
        printed = true;
        char* msg = "unknown";

        switch (state) {
            case 0:
                msg = "off or out of range";
                break;
            case 1:
                msg = "possibly disconnected";
                break;
            case 2:
                msg = "on and in range";
                break;
        }

        if (this->_debug) {
            this->_debug->print("[TFB Portal] Wireless connection: %s.\n", msg);
        }
    }

    this->_connectionState = state;
}

void tfbPortalDriver_V2::reportIn(const void* buffer, unsigned int size) {
    {
        unsigned char* inputBuffer = (unsigned char*)buffer;

        if (inputBuffer[0] != 'S' && (inputBuffer[0] != 'Z' || this->_connectionState == 2)) {
            if (this->_debug) {
                this->_debug->print("[TFB Portal] Report in : [%c] ", inputBuffer[0]);
            }

            if (this->_debug) {
                this->_debug->dump(inputBuffer, size);
            }
        }
    }

    this->internalReportIn(buffer, size);
}

void tfbPortalDriver_V2::internalReportIn(const void* buffer, unsigned int size) {
    static const tfbRfidTag::Presence states[4] = { tfbRfidTag::kNotPresent, tfbRfidTag::kPresent, tfbRfidTag::kJustDeparted,
        tfbRfidTag::kJustArrived };

    static unsigned int counter = 0;
    static char foo[4] = { 0x5F, 0x61, 0x44, 0x41 };

    unsigned char* inputBuffer = (unsigned char*)buffer;

    if (size < 1)
        return;

    if (inputBuffer[0] == 'Z') {
        this->_usZResonseTimeout = this->_config.msWirelessDisconnectTolerance * 500;
        switch (this->_connectionState) {
            case 2:
                this->connected(1);
                this->_usConnectionTime = this->_config.msWirelessDisconnectTolerance * 1000;
                break;
            case 0:
                this->resyncPortalState();
                this->mandatoryResponse(1, 3, 1000);
                return;
        }
        if (this->_connectionState == 1) {
            this->connected(2);
        }
    }

    if (size >= 7 && inputBuffer[0] == 'S') {
        if (this->_debug) {
            this->_debug->event(-1, 9, inputBuffer);
        }

        unsigned int status;
        unsigned char nextStatusSerial;

        if (!(inputBuffer[6] & 1)) {
            if (this->_debug) {
                this->_debug->print("[TFB Portal] Power-on status received.\n");
            }
            this->_state = 3;
            return;
        } else if (this->_antennaState && inputBuffer[5] != this->_lastStatusSerial && isStatusState(this->_state)) {
            unsigned int status = (inputBuffer[4] << 24) | (inputBuffer[3] << 16) | (inputBuffer[2] << 8) | inputBuffer[1];
            nextStatusSerial = this->_lastStatusSerial + 1;
            this->_lastStatusSerial = inputBuffer[5];

            if (status != this->_lastStatus || nextStatusSerial != inputBuffer[5]) {
                unsigned int t = status;
                for (int i = 0; i < PORTAL_MAX_TAGS; i++) {
                    this->_tags[i].presenceEvent(states[t % 4]);
                    t >>= 2;
                }

                if (status != this->_lastStatus) {
                    char statusBuffer[0x40];

                    int offset = sprintf(statusBuffer, "[TFB Portal] Status: ");

                    t = status;

                    for (int i = 0; i < PORTAL_MAX_TAGS; i++) {
                        offset += sprintf(&statusBuffer[offset], "%c", foo[t % 4]);
                        t >>= 2;
                    }

                    counter++;

                    sprintf(&statusBuffer[offset], " %u\n");

                    if (this->_debug) {
                        this->_debug->print(statusBuffer);
                    }
                }

                this->_lastStatus = status;
            }

            if (_platform == kPlatformAspen || _platform == kPlatformAndroid) {
                if (inputBuffer[7] != 0xAA) {
                    if (inputBuffer[2] != 0) {
                        this->_batteryRemaining = inputBuffer[8] & 0xFF;
                        this->_firmwareVersion = inputBuffer[10] << 0x8 | inputBuffer[11];
                    }

                } else {
                    if (this->_debug) {
                        this->_debug->print("Expecting 0xAA in portal response but got '%02x'", inputBuffer[7]);
                    }
                }
            }

            if (this->_state == 0xD) {
                this->_state = 0xE;
                this->resetTimeout();
            }
        }
    }

    int oldState;

    if (inputBuffer[0] != 'J') {
        oldState = this->_state;
        switch (oldState) {
            case 0:
            case 1:
                break;
            case 4: {
                if (size >= 3 && inputBuffer[0] == 'R') {
                    if (this->_debug) {
                        this->_debug->event(-1, 7, inputBuffer);
                    }

                    if (this->_debug) {
                        this->_debug->print("[TFB Portal] R response processed after %dms, time remaining %dms\n",
                          this->_usCommandElapsedTime, this->_usCommandTime / 1000);
                    }

                    this->_firmwareVersion = inputBuffer[1] << 8 | inputBuffer[2];

                    if (this->_debug) {
                        this->_debug->important_print("[TFB Portal] Portal firmware version %u.%u.\n",
                          (this->_firmwareVersion >> 8) & 0xFF, this->_firmwareVersion & 0xFF);
                    }

                    if (this->_firmwareVersion >= kMinimumPortalFirmwareRevision) {
                        this->setWriteVerifyDelay();
                        this->_LEDwait = (this->_firmwareVersion > kAudioLEDFirmwareVersion);

                        if (_platform != kPlatformWii) {
                            this->_usMinLEDSettleInterval = 0;
                        } else {
                            this->_usMinLEDSettleInterval = 16000;
                        }

                        this->_usMinColorSlideSettleInterval = 16000;
                        this->_state = 7;
                    } else {
                        if (this->_debug) {
                            this->_debug->important_print("[TFB Portal] WARNING: Portal firmware out of date.\n");
                        }

                        this->_state = 0;
                    }
                } else if (this->_debug) {
                    this->_debug->error("Expecting response 'R' but got '%c' (0x%02x).", inputBuffer[0], inputBuffer[0]);
                }
            } break;
            case 6:
                if (size >= 7 && inputBuffer[0] == 0xFA) {
                    unsigned int dongleRev = inputBuffer[5] << 8 | inputBuffer[6];
                    if (this->_debug) {
                        this->_debug->print("[TFB Portal] Dongle firmware version %u.%u.\n", (dongleRev >> 8) & 0xFF,
                          dongleRev & 0xFF);
                    }
                    if (dongleRev >= 0x11B) {
                        this->_state = 7;
                    } else {
                        if (this->_debug) {
                            this->_debug->print("[TFB Portal] WARNING: Dongle firmware out of date.\n");
                        }
                        this->_state = 0;
                    }
                } else if (this->_debug) {
                    this->_debug->error("Expecting response 0xFA but got '%c' (0x%02x).", inputBuffer[0], inputBuffer[0]);
                }
                break;
            case 8:
            case 0xA:
            case 0x10:
                if (size >= 3 && inputBuffer[0] == 'A') {
                    if (this->_debug) {
                        this->_debug->event(-1, 5, inputBuffer);
                    }
                    if (this->_debug) {
                        this->_debug->print("[TFB Portal] A response processed after %dms, time remaining %dms\n",
                          this->_usCommandElapsedTime / 1000, this->_usCommandTime / 1000);
                    }
                    this->_antennaState = inputBuffer[1] & 1;
                    if (inputBuffer[2]) {
                        this->_batteryRemaining = inputBuffer[2];
                    }
                    unsigned char addressType;
                    if (this->_platform == kPlatformAspen || this->_platform == kPlatformAndroid) {
                        if (inputBuffer[5] == 170) {
                            addressType = inputBuffer[6];
                            if (addressType == 1) {
                                this->_address[0] = inputBuffer[12] & 0xFF;
                                this->_address[1] = inputBuffer[11] & 0xFF;
                                this->_address[2] = inputBuffer[10] & 0xFF;
                                this->_address[3] = inputBuffer[9] & 0xFF;
                                this->_address[4] = inputBuffer[8] & 0xFF;
                                this->_address[5] = inputBuffer[7] & 0xFF;
                            } else {
                                this->_debug->error("Expecting address type 0x01 but got '%02x'", addressType);
                            }
                        } else if (this->_debug) {
                            this->_debug->warning("Expecting 0xAA in portal response but got '%02x'", inputBuffer[5]);
                            this->_checkBattery = true;
                        }
                    } else {
                        this->_checkBattery = (inputBuffer[3] != 119);
                    }
                    if (this->_debug) {
                        if (this->getBatteryStatus() <= kBatteryStatusGreen) {
                            addressType = 61;
                        } else {
                            addressType = 32;
                        }
                        if (this->getBatteryStatus() <= kBatteryStatusYellow) {
                            addressType = 61;
                        } else {
                            addressType = 32;
                        }
                        this->_debug->print("[TFB Portal] Battery at %d%% [%c%c] (%d/255).\n", this->getBatteryRemainingRaw(),
                          addressType, this->_batteryRemaining);
                    }

                    this->_batteryStatus = kBatteryStatusGreen;
                    if (this->_batteryRemaining <= 0xA4) {
                        this->_batteryStatus = kBatteryStatusRed;
                        this->connected(0);
                        this->_state = 0;
                        if (this->_debug) {
                            this->_debug->print("[TFB Portal] Battery power too low.\n");
                        }
                    } else {
                        if (this->_batteryRemaining <= 0xBF) {
                            this->_batteryStatus = kBatteryStatusYellow;
                        }
                        if (this->_state == 10 && this->_antennaState) {
                            this->_state = 9;
                        } else if (this->_state != 8) {
                            if (this->_antennaState) {
                                this->_state = 12;
                            } else {
                                this->_state = 14;
                            }
                            this->_usPowerTickle = 10000000;
                            this->connected(this->_usPowerTickle);
                            this->_state = 7;
                        }
                    }
                } else if (this->_debug) {
                    this->_debug->error("Expecting response 'A' but got '%c' (0x%02x).", inputBuffer[0], inputBuffer[0]);
                }
                break;
            case 0x11:
            case 0x14:
                if (size >= 3 && inputBuffer[0] == 'Q') {
                    if (this->_debug) {
                        this->_debug->event(-1, 1, inputBuffer);
                    }
                    if (this->_debug) {
                        this->_debug->print("[TFB Portal] Q response processed after %dms, time remaining %dms\n",
                          this->_usCommandElapsedTime / 1000, this->_usCommandTime / 1000);
                    }
                    unsigned int maxBlocks = (size - 3) / 16;
                    unsigned int blockCount = inputBuffer[1] & 0xFF;
                    if (maxBlocks < blockCount) {
                        blockCount = maxBlocks;
                    } else {
                        maxBlocks = blockCount;
                    }
                    int tagIndex = inputBuffer[1] & 0xF;
                    int tagBlock = inputBuffer[2];
                    if (tagIndex == this->_ioTagIndex && tagBlock == this->_ioTagBlock) {
                        if (this->_state == 20) {
                            this->_tags[tagIndex].writeVerified(tagBlock, blockCount, &inputBuffer[3]);
                        } else {
                            this->_tags[tagIndex].dataRead(tagBlock, blockCount, &inputBuffer[3]);
                        }
                    }
                    if (this->_debug) {
                        if (this->_config.sendExtraColorCommands) {
                            this->_usWriteVerifyDelay = 15;
                        } else {
                            this->_usWriteVerifyDelay = 14;
                        }
                        this->_config.msWriteVerifyDelay = this->_usWriteVerifyDelay;
                    } else {
                        this->_usWriteVerifyDelay = 12;
                    }
                    this->_state = -1;
                    this->_ioTagBlock = -1;
                } else if (this->_debug) {
                    this->_debug->error("Expecting response 'Q' but got '%c' (0x%02x).", inputBuffer[0], inputBuffer[0]);
                }
                break;
            case 0x12:
                if (size >= 3 && inputBuffer[0] == 'W') {
                    if (this->_debug) {
                        this->_debug->event(-1, 3, inputBuffer);
                    }
                    if (this->_debug) {
                        this->_debug->print("[TFB Portal] W response processed after %dms, time remaining %dms\n",
                          this->_usCommandElapsedTime / 1000, this->_usCommandTime / 1000);
                    }
                    int tagIndex = inputBuffer[1] & 0xF;
                    int tagBlock = inputBuffer[2];
                    if (tagIndex == this->_ioTagIndex && tagBlock == this->_ioTagBlock) {
                        if (this->_tags[tagIndex]._rawIo) {
                            unsigned int maxBlocks = (size - 3) / 16;
                            unsigned int blockCount = inputBuffer[1] / 16;
                            if (maxBlocks < blockCount) {
                                blockCount = maxBlocks;
                            } else {
                                maxBlocks = blockCount;
                            }
                            this->_tags[tagIndex].writeVerified(tagBlock, blockCount, &inputBuffer[3]);
                            if (this->_debug) {
                                if (this->_config.sendExtraColorCommands) {
                                    this->_usWriteVerifyDelay = 15;
                                } else {
                                    this->_usWriteVerifyDelay = 14;
                                }
                                this->_config.msWriteVerifyDelay = this->_usWriteVerifyDelay;
                            } else {
                                this->_usWriteVerifyDelay = 12;
                            }
                            this->_state = -1;
                            this->_ioTagBlock = -1;
                        } else {
                            this->_state = 19;
                            this->_usCommandElapsedTime = 0;
                        }
                    } else {
                        this->_state = 14;
                        this->_ioTagBlock = -1;
                    }
                } else if (this->_debug) {
                    this->_debug->error("Expecting response 'W' but got '%c' (0x%02x).", inputBuffer[0], inputBuffer[0]);
                }
                break;
            default:
                if (this->_debug) {
                    this->_debug->warning("Response '%c' (0x%02x) unexpected at this time.", inputBuffer[0], inputBuffer[0]);
                }
                break;
            case 0x15:
                if (size >= 2 && inputBuffer[0] == 'M') {
                    this->_audioState = inputBuffer[1] == 1;
                }
                this->_state = 14;
                break;
        }
    }

    if (this->_state == 7) {
        this->setConfiguration(this->_config);
        this->resyncPortalState();

        if (this->_config.msBatteryTestDuration != 0) {
            this->_batteryStatus = kBatteryStatusGreen;
            this->mandatoryResponse(8, 9, this->_config.msBatteryTestDuration);

        } else {
            this->_state = 9;
        }

        this->_usPowerTickle = 0;
    } else if (this->_state != oldState) {
        this->resetTimeout();
    }
}

unsigned int tfbPortalDriver_V2::oldColorCommand(unsigned int led, unsigned char* outBuffer, unsigned int color) {
    this->_usLEDSettleTime = (this->_LEDwait != 0) ? this->_config.msLEDSettleTime * 1000 : this->_usMinLEDSettleInterval;

    if (led > 1)
        led = 0;

    this->_lastColor[led] = color;
    outBuffer[0] = this->_colorCommand[led];
    outBuffer[1] = (color >> 0x10) & 0xFF;
    outBuffer[2] = (color >> 0x8) & 0xFF;
    outBuffer[3] = color & 0xFF;

    return 4;
}

unsigned char roundToMultiple(unsigned char n, unsigned char roundTo) {
    return 0;
}

unsigned int tfbPortalDriver_V2::newColorCommand(unsigned int led, unsigned char* outBuffer, unsigned int color) {}

unsigned int tfbPortalDriver_V2::colorCommand(unsigned int led, unsigned char* outBuffer, unsigned int color) {
    if (this->_firmwareVersion < kAudioLEDFirmwareVersion) {
        return oldColorCommand(led, outBuffer, color);
    } else {
        return newColorCommand(led, outBuffer, color);
    }
}

unsigned int tfbPortalDriver_V2::startAutoColorCycleCommand(unsigned char* outBuffer) {
    outBuffer[0] = 'B';
    return 1;
}

unsigned int tfbPortalDriver_V2::stopAutoColorCycleCommand(unsigned int led, unsigned char* outBuffer, unsigned int color) {
    if ((this->getPlatform() == kPlatformAspen || this->getPlatform() == kPlatformAndroid) && led == 2) {
        return 0;
    }

    outBuffer[0] = 'J';
    outBuffer[1] = led;
    outBuffer[2] = (color >> 0x10) & 0xFF;
    outBuffer[3] = (color >> 8) & 0xFF;
    outBuffer[4] = color & 0xFF;
    outBuffer[5] = 50;
    this->_usColorSlideSettleTime = this->_usMinColorSlideSettleInterval;
    return 6;
}

unsigned int tfbPortalDriver_V2::colorSlideCommand(unsigned int led, unsigned char* outBuffer, unsigned int color) {}

unsigned int tfbPortalDriver_V2::desiredColorCommand(unsigned char* outBuffer) {}

unsigned int tfbPortalDriver_V2::reportOut(void* buffer, unsigned int size) {
    unsigned char* outBuffer = (unsigned char*)buffer;

    if (this->hasWorkToDo()) {
        this->activityTickle();
    }
    if (this->_config.delayAfterCommands && this->_usCommandElapsedTime < 1000 * this->_config.msCommandDelay) {
        return 0;
    }
    if (this->_usLEDSettleTime || this->_usColorSlideSettleTime) {
        return 0;
    }

    if (this->_usIdleTime == 0) {
        int led;

        for (led = 0; led < 3; led++) {
            if (this->_lastColor[led] != 0) {
                if (this->_debug) {
                    this->_debug->print("[TFB Portal] Entering idle mode.\n");
                }

                return this->colorCommand(led, outBuffer, 0);
            }
        }
        return 0;
    }

    unsigned int toSend = this->internalReportOut(buffer, size);

    if (toSend && (outBuffer[0] != 'S' || this->_config.msStatusPollPeriod == 0)) {
        if (this->_debug) {
            this->_debug->print("[TFB Portal] Report out: [%c] ", outBuffer[0]);
        }
        if (this->_debug) {
            this->_debug->dump(buffer, toSend);
        }
    }
    return toSend;
}

bool tfbPortalDriver_V2::hasWorkToDo() {
    switch (this->_state) {
        case 0xE:
            if (this->_antennaState) {
                for (unsigned int i = 0; i < PORTAL_MAX_TAGS; i++) {
                    unsigned int blockOffset, blockCount;
                    if (this->_tags[i].getPendingRead(blockOffset, blockCount)) {
                        return true;
                    }
                    if (this->_tags[i].getPendingWrite(blockOffset, blockCount, 0x0, 1)) {
                        return true;
                    }
                }
            }
            if (!this->_audioSettingChanged) {
                break;
            }
            return true;
        case 3:
        case 0x13:
        case 0x15:
            return true;
    }
    return false;
}

unsigned int tfbPortalDriver_V2::internalReportOut(void* buffer, unsigned int size) {
    if (size < 0x13) {
        if (this->_debug) {
            this->_debug->error("Buffer too small.");
        }
        return 0;
    }

    unsigned char* outBuffer = (unsigned char*)buffer;

    if (this->_antennaState && this->_state == 14 && this->_config.msStatusPollPeriod != 0 && this->_usStatusTime == 0) {
        this->_state = 12;
        this->_usStatusTime = this->_config.msStatusPollPeriod * 1000;
    }

    unsigned int vol;

    switch (this->_state) {
        case 2:
            if (this->_usCommandElapsedTime >= 10000) {
                this->resetTimeout();
                this->resyncPortalState();
                outBuffer[0] = 'R';
                outBuffer[1] = 0;
                this->mandatoryResponse(4, 3);
                if (this->_debug) {
                    this->_debug->event(-1, 6, outBuffer);
                }
                return 2;
            }
        case 3:
            break;
        case 5:
            outBuffer[0] = 0xFA;
            this->mandatoryResponse(6, 5);
            return 1;
        case 8:
            if (!this->_usPowerTickle) {
                this->_usPowerTickle = 200000;
                outBuffer[0] = 'A';
                outBuffer[1] = 1;
                return 2;
            }
            return this->colorCommand(0, outBuffer, 0xFFFFFF);
        case 9:
            outBuffer[0] = 'A';
            outBuffer[1] = 0;
            this->mandatoryResponse(10, 9);
            if (this->_debug) {
                this->_debug->event(-1, 4, outBuffer);
            }
            return 2;
        case 0xC:
            outBuffer[0] = 'S';
            this->mandatoryResponse(13, 12);
            if (this->_debug) {
                this->_debug->event(-1, 8, outBuffer);
            }
            return 1;
        case 0xE:
            if (this->_connectionState == true) {
                outBuffer[0] = 'S';
                return 1;
            }
            if (this->_audioEnable != this->_audioState && this->_firmwareVersion >= kAudioLEDFirmwareVersion) {
                outBuffer[0] = 'M';
                outBuffer[1] = this->_audioEnable;
                this->mandatoryResponse(21, 14, 40);
                if (this->_firmwareVersion < 0x218) {
                    this->_audioState = this->_audioEnable;
                }
                return 2;
            }
            if (this->_antennaState) {
                unsigned int outSize = this->checkForReads(outBuffer);
                if (outSize != 0) {
                    return outSize;
                }
                int stopIndex = this->_ioTagIndex;
                for (int i = this->_ioTagIndex; i == stopIndex; i++) {
                    unsigned int blockOffset, blockCount;
                    unsigned int maxBlocks;
                    if ((size - 3) >> 4) {
                        maxBlocks = (size - 3) >> 4;
                    } else {
                        maxBlocks = 1;
                    }

                    if (this->_tags[i].getPendingWrite(blockOffset, blockCount, 0x0, 3) && blockCount) {
                        this->_ioTagIndex = i;
                        this->_ioTagBlock = blockOffset;
                        this->mandatoryResponse(18, 14);
                        outBuffer[0] = 'W';
                        outBuffer[1] = (16 * blockCount) | i;
                        outBuffer[2] = blockOffset;
                        if (this->_debug) {
                            this->_debug->event(i, 2, outBuffer);
                        }
                        return 16 * blockCount + 3;
                    }
                }
                if (this->_antennaEnable == this->_antennaState && (!this->_checkBattery || this->_usPowerTickle != 0)) {
                    outBuffer[0] = 'A';
                    outBuffer[1] = this->_antennaEnable;
                    this->mandatoryResponse(69, 69);
                    this->_usPowerTickle = 10000000;
                    if (this->_debug) {
                        this->_debug->event(-1, 4, outBuffer);
                    }
                    return 2;
                } else {
                    if (!this->_audioSettingChanged || this->getPlatform() == kPlatformAspen ||
                      this->getPlatform() != kPlatformAndroid) {
                        vol = 63 * this->_audioVolumeLevel / 100;
                        outBuffer[0] = 'M';
                        outBuffer[1] = 0;
                        outBuffer[2] = this->_audioModulationEnable;
                        outBuffer[3] = vol & 0x3F;
                        this->_lastColor[1] = -1;
                        this->_audioSettingChanged = false;
                        return 4;
                    }
                }
            }
        case 0xF:
            this->_state = 14;
            return this->desiredColorCommand(outBuffer);
        case 0x13:
            if (this->_usCommandElapsedTime > this->_usWriteVerifyDelay) {
                unsigned int blockOffset, blockCount;
                if (this->_tags[this->_ioTagIndex].getPendingWrite(blockOffset, blockCount, 0x0, 1) && blockCount &&
                  blockOffset == this->_ioTagBlock) {
                    this->mandatoryResponse(20, 19);
                    outBuffer[0] = 'Q';
                    outBuffer[1] = this->_ioTagIndex | 0x10;
                    outBuffer[2] = this->_ioTagBlock;
                    if (this->_debug) {
                        this->_debug->event(this->_ioTagIndex, 0, outBuffer);
                    }
                    return 3;
                } else {
                    this->_state = 14;
                    return 0;
                }
            }
    }
    return 0;
}

unsigned int tfbPortalDriver_V2::checkForReads(unsigned char* outBuffer) {}

void tfbPortalDriver_V2::setWriteVerifyDelay() {
    if (this->_config.msWriteVerifyDelay == -1) {
        this->_usWriteVerifyDelay = 40000;
    } else if (this->_firmwareVersion == 0x13C) {
        this->_usWriteVerifyDelay = 0;
    } else {
        this->_usWriteVerifyDelay = this->_config.msWriteVerifyDelay * 1000;
    }
}

bool tfbRfidTag::shouldEncryptBlock(unsigned int block) const {
    return tfbPortalAlgorithms_ShouldEncryptBlock(block);
}

bool tfbRfidTag::canEncryptBlock(unsigned int block) const {
    return !this->shouldEncryptBlock(block) || this->areBlocksCached(0, 2);
}

bool tfbRfidTag::isBlockCached(unsigned int block) const {
    return (1 << (block % 8)) & this->_blockCached[block / 8];
}

void tfbRfidTag::setBlockCached(unsigned int block, bool cached) {
    if (cached) {
        this->_blockCached[block / 8] |= (1 << (block % 8));
    } else {
        this->_blockCached[block / 8] &= !(1 << (block % 8));
    }
}

bool tfbRfidTag::areBlocksCached(unsigned int start, unsigned int count) const {
    int end = start + count;

    for (int i = start; i < end; i++) {
        if (!this->isBlockCached(i))
            return false;
    }

    return true;
}

void tfbRfidTag::setBlocksCached(unsigned int start, unsigned int count, bool cached) {
    int end = start + count;
    for (int i = start; i < end; i++) {
        this->setBlockCached(i, cached);
    }
}

unsigned char* tfbRfidTag::getCachedMemory(unsigned int blockOffset, unsigned int blockCount, bool includeSectorKeyBlocks) const {
    if (this->_tagData == 0x0) {
        return 0x0;
    }

    if (blockCount < 1) {
        return 0x0;
    }

    if (blockOffset + blockCount > 0x40) {
        return 0x0;
    }

    for (unsigned int b = blockOffset; b < blockOffset + blockCount; b++) {
        if (!includeSectorKeyBlocks && this->isAccessControlBlock(b)) {
            if (blockCount == 1) {
                return 0x0;
            }
        } else if (!this->isBlockCached(b)) {
            return 0x0;
        }
    }

    return &this->_tagData[blockOffset << 4];
}

bool tfbRfidTag::isAccessControlBlock(unsigned int blockIndex) {
    return tfbPortalAlgorithms_IsAccessControlBlock(blockIndex);
}

tfbRfidTag::Presence tfbRfidTag::getPresence() const {
    return this->_presence;
}

bool tfbRfidTag::isPresent() const {
    return this->_presence == kPresent || this->_presence == kJustArrived;
}

bool tfbRfidTag::getPendingWrite(unsigned int& blockOffset, unsigned int& blockCount, void* blockData, unsigned int maxBlocks) {}

void tfbRfidTag::writeVerified(unsigned int blockIndex, unsigned int blockCount, const void* blockData) {}

bool tfbRfidTag::getPendingRead(unsigned int& blockOffset, unsigned int& blockCount) {}

void tfbRfidTag::dataRead(unsigned int blockIndex, unsigned int blockCount, const void* blockData) {}

bool tfbRfidTag::isBusy() const {
    switch (this->_ioState) {
        case kIoStateReadPending:
        case kIoStateWritePending:
            return true;
        default:
            return false;
    }
}

bool tfbRfidTag::isError() const {
    switch (this->_ioState) {
        case kIoStateError:
            return true;
        default:
            return false;
    }
}

bool tfbRfidTag::readWrite(unsigned int offset, void* data, unsigned int size, bool write) {
    if (!this->_tagData)
        return false;
    if ((this->_presence == kPresent || this->_presence == kJustArrived) && !this->_present) {
        return false;
    }
    if (this->isBusy()) {
        return false;
    }
    this->_ioState = kIoStateIdle;
    if (offset & 0xF)
        return false;
    if (size == 0 || (size & 0xF))
        return false;
    if (offset + size > 0x400)
        return false;

    this->_ioBlockOffset = offset / 0x10;
    this->_ioBlockCount = size / 0x10;
    this->_ioBlockData = data;
    this->_ioState = (write) ? kIoStateWritePending : kIoStateReadPending;
    this->_rawIo = false;
    return true;
}

bool tfbRfidTag::read(unsigned int offset, unsigned int size, int priority) {
    unsigned int blockOffset;
    unsigned int blockCount;
    if (!this->readWrite(offset, 0x0, size, false))
        return false;
    this->_ioPriority = priority;
    if (this->areBlocksCached(offset / 0x10, size / 0x10)) {
        this->_ioState = kIoStateIdle;
    }
    return true;
}

bool tfbRfidTag::write(unsigned int offset, const void* data, unsigned int size) {
    return this->readWrite(offset, (void*)data, size, true);
}

tfbRfidTag::tfbRfidTag() {
    this->_presence = kNotPresent;
    this->_present = false;
    this->_tagChange = false;
    this->_ioState = kIoStateIdle;
    this->_ioPriority = 0;
    this->_debug = 0x0;
    this->_tagData = 0x0;
    this->_rawIo = false;
    this->clear();
}

tfbRfidTag::~tfbRfidTag() {}

void tfbRfidTag::update() {}

#ifndef VERSION_SKNP52
void tfbRfidTag::forceReset() {
    this->presenceEvent(kJustDeparted);
}
#endif

bool tfbRfidTag::getAwaitingDeparture() {
    return this->_awaitingDeparture;
}

void tfbRfidTag::presenceEvent(tfbRfidTag::Presence s) {
    IoState oldIoState = this->_ioState;

    if (s == kJustDeparted || s == kNotPresent) {
        this->_awaitingDeparture = false;
    }

    if (s == kJustArrived || s == kJustDeparted || this->_present == (s != kPresent && s != kJustArrived)) {
        if (this->_tagData == 0x0) {
            this->_tagData = (unsigned char*)this->_portalDriver->getBuffer();
            if (this->_tagData != 0x0) {
                memset(this->_tagData, 0, 0x400);
            }
        } else if (s == kPresent || s == kJustArrived) {
            this->_portalDriver->putBuffer(this->_tagData);
        }

        this->clear();
        this->_tagChange = true;
        this->_rawIo = false;
    }

    this->_present = (s == kPresent || s == kJustArrived);

    if (s != kPresent && oldIoState != kIoStateIdle) {
        this->_ioState = kIoStateError;
    }
}

void tfbRfidTag::clear() {
    if (this->_ioState != kIoStateIdle) {
        this->_ioState = kIoStateError;
    }
    memset(this->_blockCached, 0, 8);
    memset(this->_blockIsZero, 0, 8);
}

bool tfbRfidTag::isFactoryZero(unsigned int block) const {
    return (1 << (block & 7)) & this->_blockIsZero[block >> 3];
}

void tfbRfidTag::checkIfBlockIsZero(unsigned int block, const unsigned char* blockData) {
    for (unsigned int i = 0; i < 0x10; i++) {
        if (blockData[i] != 0) {
            this->_blockIsZero[block >> 3] &= ~(1 << (block & 7));
            return;
        }
    }
    this->_blockIsZero[block >> 3] |= 1 << (block & 7);
}

void tfbRfidTag::setDebugObject(tfbPortalDebug* aDebug) {
    this->_debug = aDebug;
}
