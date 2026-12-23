#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIPhysicName[10];

class APIPhysic {
  public:
};

class GLAPIPhysic : public GLBaseAPI_t<APIPhysic, APIPhysicName> {
    virtual void InitAPI();
};
