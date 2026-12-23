#pragma once

#include "GL/GLBaseAPI.h"

extern const char API3dObjName[9];

class API3dObj {
  public:
};

class GLAPI3dObj : public GLBaseAPI_t<API3dObj, API3dObjName> {
    virtual void InitAPI();
};
