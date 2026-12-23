#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIAudio2Name[10];

class APIAudio2 {
  public:
};

class GLAPIAudio2 : public GLBaseAPI_t<APIAudio2, APIAudio2Name> {
    virtual void InitAPI();
};
