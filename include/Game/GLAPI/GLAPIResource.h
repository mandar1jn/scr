
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIResourceName[12];

class APIResource {
  public:
};

class GLAPIResource : public GLBaseAPI_t<APIResource, APIResourceName> {
    virtual void InitAPI();
};
