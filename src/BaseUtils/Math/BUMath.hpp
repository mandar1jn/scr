#pragma once
#include "BUMath.h"

template <typename T>
T BUMin(T val) {}

template <typename T>
T BUMin(T a, T b) {}

template <typename T>
T BUMax(T a, T b) {}

template <typename T>
bool BUIsPow2(T val) {}

float BUClampF(float, float, float) {}
bool IsZero(const float&) {}
unsigned int BUPopCount(unsigned int _uiVal) {}
unsigned char BUColorFtoI(const float&) {}
unsigned int GetBits(const float&) {}
float BUInvLerp(float, float, float) {}
float BUTruncateFtoF(const float&) {}
unsigned int BULerp(float, unsigned int, unsigned int) {}
