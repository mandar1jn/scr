
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIDebugName[9];

class APIDebug {
  public:
};

class GLAPIDebug : public GLBaseAPI_t<APIDebug, APIDebugName> {
    virtual void InitAPI();
};
