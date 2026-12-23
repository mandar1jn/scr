
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIDecalName[9];

class APIDecal {
  public:
};

class GLAPIDecal : public GLBaseAPI_t<APIDecal, APIDecalName> {
    virtual void InitAPI();
};
