
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIEmitterName[11];

class APIEmitter {
  public:
};

class GLAPIEmitter : public GLBaseAPI_t<APIEmitter, APIEmitterName> {
    virtual void InitAPI();
};
