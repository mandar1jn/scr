#include "GL/GLLogicMgr.hpp"
#include "GLAPI/GLAPIWiiU.h"

APIWIIU* gpAPIWIIU;
void (*gNewFn)(unsigned int _uiSize);
void (*gNewStateArrayFn)(unsigned int _uiSize, unsigned int _uiCRC);
void (*gDeleteFn)(void *);

void* LogicNewFn(unsigned int _uiSize)
{
    return 0x0; 
}

GLLogicMgrBC::GLLogicMgrBC()
{
    this->mAPIWIIU = GLAPIWIIU();

    this->mAPIWIIU.Init();
    gpAPIWIIU = &this->mAPIWIIU.mAPI;
}
