
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIContentName[11];

class APIContent {
  public:
};

class GLAPIContent : public GLBaseAPI_t<APIContent, APIContentName> {
    virtual void InitAPI();
};
