#pragma once

#include "Stream/BUStream.h"

class BUMemStreamNode {
  public:
    BUMemStreamNode() {
        pMem = 0x0;
        pNext = 0x0;
        uiSize = 0;
    }

    char* pMem;
    BUMemStreamNode* pNext;
    unsigned int uiSize;
};

class BUMemStream : public BUStream {
  public:
    void* UpdateBuf(bool _bBlock, unsigned long long);
    void FlushBuf(bool _bBlock);
    void Close();
    unsigned long long SetPos(unsigned long long _uiPos);

    BUMemStream(unsigned int _uiSize, unsigned int) {}
    ~BUMemStream() {}
    void DeleteBufferNodes() {}

  private:
    BUMemStreamNode* mpBufferNodes;
    BUMemStreamNode* mpCurrentNode;
    unsigned int muiCurrentNodePos;
    unsigned int muiNodeSize;
    bool mbAllocated;
};
