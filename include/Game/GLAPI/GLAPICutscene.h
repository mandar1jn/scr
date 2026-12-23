
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APICutsceneName[12];

class APICutscene {
  public:
};

class GLAPICutscene : public GLBaseAPI_t<APICutscene, APICutsceneName> {
    virtual void InitAPI();
};
