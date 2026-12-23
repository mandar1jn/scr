
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIHUDName[7];

class APIHUD {
  public:
};

class GLAPIHUD : public GLBaseAPI_t<APIHUD, APIHUDName> {
    virtual void InitAPI();
};
