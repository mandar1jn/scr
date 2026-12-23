
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIMovieName[9];

class APIMovie {
  public:
};

class GLAPIMovie : public GLBaseAPI_t<APIMovie, APIMovieName> {
    virtual void InitAPI();
};
