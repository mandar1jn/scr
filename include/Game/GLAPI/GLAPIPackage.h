
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIPackageName[11];

class APIPackage {
  public:
};

class GLAPIPackage : public GLBaseAPI_t<APIPackage, APIPackageName> {
    virtual void InitAPI();
};
