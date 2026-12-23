
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIScriptName[10];

class APIScript {
  public:
};

class GLAPIScript : public GLBaseAPI_t<APIScript, APIScriptName> {
    virtual void InitAPI();
};
