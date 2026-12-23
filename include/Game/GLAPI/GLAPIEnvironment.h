
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIEnvironmentName[15];

class APIEnvironment {
  public:
};

class GLAPIEnvironment : public GLBaseAPI_t<APIEnvironment, APIEnvironmentName> {
    virtual void InitAPI();
};
