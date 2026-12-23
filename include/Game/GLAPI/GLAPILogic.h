
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APILogicName[9];

class APILogic {
  public:
};

class GLAPILogic : public GLBaseAPI_t<APILogic, APILogicName> {
    virtual void InitAPI();
};
