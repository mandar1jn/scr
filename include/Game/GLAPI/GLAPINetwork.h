
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APINetworkName[11];

class APINetwork {
  public:
};

class GLAPINetwork : public GLBaseAPI_t<APINetwork, APINetworkName> {
    virtual void InitAPI();
};
