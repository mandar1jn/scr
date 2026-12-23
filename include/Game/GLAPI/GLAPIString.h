
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIStringName[10];

class APIString {
  public:
};

class GLAPIString : public GLBaseAPI_t<APIString, APIStringName> {
    virtual void InitAPI();
};
