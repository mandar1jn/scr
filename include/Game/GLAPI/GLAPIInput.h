
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIInputName[9];

class APIInput {
  public:
};

class GLAPIInput : public GLBaseAPI_t<APIInput, APIInputName> {
    virtual void InitAPI();
};
