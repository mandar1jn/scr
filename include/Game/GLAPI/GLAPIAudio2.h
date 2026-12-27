#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIAudioName[9];

class APIAudio2 {
  public:
};

class GLAPIAudio2 : public GLBaseAPI_t<APIAudio2, APIAudioName> {
    virtual void InitAPI();
};
