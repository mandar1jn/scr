
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APISkylanderPortalName[19];

class APISkylanderPortal {
  public:
};

class GLAPISkylanderPortal : public GLBaseAPI_t<APISkylanderPortal, APISkylanderPortalName> {
    virtual void InitAPI();
};
