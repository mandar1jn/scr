#include "GLAPI/GLAPIInstall.h"

const char APIInstallName[11] = "APIInstall";

bool GLAPIInstall::IsChunkInstalled(unsigned int){return true;}
void GLAPIInstall::DebugRequestNextChunk(){}
float GLAPIInstall::GetProgress(unsigned int){return -1;}

void GLAPIInstall::InitAPI()
{
    this->mAPI.IsChunkInstalled = GLAPIInstall::IsChunkInstalled;
    this->mAPI.DebugRequestNextChunk = GLAPIInstall::DebugRequestNextChunk;
    this->mAPI.GetProgress = GLAPIInstall::GetProgress;
}
