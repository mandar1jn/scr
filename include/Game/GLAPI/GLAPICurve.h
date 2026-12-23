
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APICurveName[9];

class APICurve {
  public:
};

class GLAPICurve : public GLBaseAPI_t<APICurve, APICurveName> {
    virtual void InitAPI();
};
