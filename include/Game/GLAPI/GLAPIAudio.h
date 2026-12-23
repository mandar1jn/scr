
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIAudioName[9];

class APIAudio {
  public:
};

class GLAPIAudio : public GLBaseAPI_t<APIAudio, APIAudioName> {
    virtual void InitAPI();
};
