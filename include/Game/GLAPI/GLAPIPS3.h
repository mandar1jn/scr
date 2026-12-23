
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIPS3Name[7];

class APIPS3 {
  public:
};

class GLAPIPS3 : public GLBaseAPI_t<APIPS3, APIPS3Name> {
    virtual void InitAPI();
};
