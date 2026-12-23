
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIWIIName[7];

class APIWII {
  public:
};

class GLAPIWII : public GLBaseAPI_t<APIWII, APIWIIName> {
    virtual void InitAPI();
};
