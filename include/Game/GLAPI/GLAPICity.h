
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APICityName[8];

class APICity {
  public:
};

class GLAPICity : public GLBaseAPI_t<APICity, APICityName> {
    virtual void InitAPI();
};
