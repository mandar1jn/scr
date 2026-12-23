#include "BUTimer.h"

float BUTimerBC::sfInvFrequency;
float BUTimerBC::sfFrequency;

BUTimerInit BUTimerInit::gTimerInit = BUTimerInit();

BUTimerInit::BUTimerInit() {
    BUTimerBC::sfFrequency = (double)(*(unsigned long*)0x800000F8) / ((unsigned long long)1 << 52); // TODO: find cleaner
    BUTimerBC::sfInvFrequency = 1 / BUTimerBC::sfFrequency;
}
