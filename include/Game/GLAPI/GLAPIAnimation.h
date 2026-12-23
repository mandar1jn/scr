
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIAnimationName[13];

class APIAnimation {
  public:
};

class GLAPIAnimation : public GLBaseAPI_t<APIAnimation, APIAnimationName> {
    virtual void InitAPI();
};
