
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APILightName[9];

class APILight {
  public:
};

class GLAPILight : public GLBaseAPI_t<APILight, APILightName> {
    virtual void InitAPI();
};
