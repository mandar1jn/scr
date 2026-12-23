
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIWebName[7];

class APIWeb {
  public:
};

class GLAPIWeb : public GLBaseAPI_t<APIWeb, APIWebName> {
    virtual void InitAPI();
};
