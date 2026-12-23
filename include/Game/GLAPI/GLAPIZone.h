
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIZoneName[8];

class APIZone {
  public:
};

class GLAPIZone : public GLBaseAPI_t<APIZone, APIZoneName> {
    virtual void InitAPI();
};
