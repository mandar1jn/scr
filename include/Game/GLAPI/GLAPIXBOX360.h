
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIXBOX360Name[11];

class APIXBOX360 {
  public:
};

class GLAPIXBOX360 : public GLBaseAPI_t<APIXBOX360, APIXBOX360Name> {
    virtual void InitAPI();
};
