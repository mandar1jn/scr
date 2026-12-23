
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIMoveRecognitionName[19];

class APIMoveRecognition {
  public:
};

class GLAPIMoveRecognition : public GLBaseAPI_t<APIMoveRecognition, APIMoveRecognitionName> {
    virtual void InitAPI();
};
