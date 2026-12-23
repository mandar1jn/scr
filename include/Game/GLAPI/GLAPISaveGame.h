
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APISaveGameName[12];

class APISaveGame {
  public:
};

class GLAPISaveGame : public GLBaseAPI_t<APISaveGame, APISaveGameName> {
    virtual void InitAPI();
};
