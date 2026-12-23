
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIXB1Name[7];

class APIXB1 {
  public:
};

class GLAPIXB1 : public GLBaseAPI_t<APIXB1, APIXB1Name> {
    virtual void InitAPI();
};
