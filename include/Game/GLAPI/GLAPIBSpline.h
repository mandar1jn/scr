#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIBSplineName[11];

class APIBSpline {
  public:
};

class GLAPIBSpline : public GLBaseAPI_t<APIBSpline, APIBSplineName> {
    virtual void InitAPI();
};
