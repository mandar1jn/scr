#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIMoodboxName[11];

class APIMoodbox {
  public:
};

class GLAPIMoodbox : public GLBaseAPI_t<APIMoodbox, APIMoodboxName> {
    virtual void InitAPI();
};
