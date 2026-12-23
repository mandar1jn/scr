
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIOnlineName[10];

class APIOnline {
  public:
};

class GLAPIOnline : public GLBaseAPI_t<APIOnline, APIOnlineName> {
    virtual void InitAPI();
};
