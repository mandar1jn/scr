
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIUtilName[8];

class APIUtil {
  public:
};

class GLAPIUtil : public GLBaseAPI_t<APIUtil, APIUtilName> {
    virtual void InitAPI();
};
