
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIGraphicsName[12];

class APIGraphics {
  public:
};

class GLAPIGraphics : public GLBaseAPI_t<APIGraphics, APIGraphicsName> {
    virtual void InitAPI();
};
