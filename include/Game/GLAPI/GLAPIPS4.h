
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIPS4Name[7];

class APIPS4 {
  public:
};

class GLAPIPS4 : public GLBaseAPI_t<APIPS4, APIPS4Name> {
    virtual void InitAPI();
};
