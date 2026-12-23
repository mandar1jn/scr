
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIComScoreName[12];

class APIComScore {
  public:
};

class GLAPIComScore : public GLBaseAPI_t<APIComScore, APIComScoreName> {
    virtual void InitAPI();
};
