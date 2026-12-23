
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIReplicaName[11];

class APIReplica {
  public:
};

class GLAPIReplica : public GLBaseAPI_t<APIReplica, APIReplicaName> {
    virtual void InitAPI();
};
