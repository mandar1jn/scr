
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIWindowsName[11];

class APIWindows {
  public:
};

class GLAPIWindows : public GLBaseAPI_t<APIWindows, APIWindowsName> {
    virtual void InitAPI();
};
