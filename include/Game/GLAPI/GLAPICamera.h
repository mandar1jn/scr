#pragma once

#include "GL/GLBaseAPI.h"

extern const char APICameraName[10];

class APICamera {
  public:
};

class GLAPICamera : public GLBaseAPI_t<APICamera, APICameraName> {
    virtual void InitAPI();
};
