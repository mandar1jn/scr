
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIEngineName[10];

class APIEngine {
  public:
};

class GLAPIEngine : public GLBaseAPI_t<APIEngine, APIEngineName> {
    virtual void InitAPI();
};
