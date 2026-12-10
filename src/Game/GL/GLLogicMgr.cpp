#include "GL/GLLogicMgr.hpp"

void (*gNewFn)(unsigned int _uiSize);
void (*gNewStateArrayFn)(unsigned int _uiSize, unsigned int _uiCRC);
void (*gDeleteFn)(void *);

void* LogicNewFn(unsigned int _uiSize)
{
    return 0x0; 
}
