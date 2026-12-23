
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIGameObjName[11];

class APIGameObj {
  public:
};

class GLAPIGameObj : public GLBaseAPI_t<APIGameObj, APIGameObjName> {
    virtual void InitAPI();
};
