
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIGraphName[9];

class APIGraph {
  public:
};

class GLAPIGraph : public GLBaseAPI_t<APIGraph, APIGraphName> {
    virtual void InitAPI();
};
