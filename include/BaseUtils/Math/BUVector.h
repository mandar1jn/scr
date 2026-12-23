#pragma once

class BUVector4BC {
  public:
    float x;
    float y;
    float z;
    float w;
};

class BUVector4Imp : public BUVector4BC {};

class BUVector4 : public BUVector4Imp {};

#include "BUVector3.h"
#include "wii/BUVector4_wii.h"
