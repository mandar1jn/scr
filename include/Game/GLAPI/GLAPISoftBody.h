
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APISoftBodyName[12];

class APISoftBody {
  public:
};

class GLAPISoftBody : public GLBaseAPI_t<APISoftBody, APISoftBodyName> {
    virtual void InitAPI();
};
