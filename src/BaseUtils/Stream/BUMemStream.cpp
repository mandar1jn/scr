#include "Stream/BUMemStream.h"

#include <string.h>

void* BUMemStream::UpdateBuf(bool _bBlock, unsigned long long) {
    this->FlushBuf(_bBlock);
    return 0x0;
}

void BUMemStream::FlushBuf(bool _bBlock) {
    if (this->mbAllocated == 0) {
        return;
    }

    if (this->mpCurrentNode->pNext == 0) {
        BUMemStreamNode* pNext = new BUMemStreamNode();

        memset(pNext, 0, sizeof(BUMemStreamNode));
        pNext->uiSize = this->muiNodeSize;
        pNext->pMem = new char[this->muiNodeSize];
        memset(pNext->pMem, 0, this->muiNodeSize);
        this->mpCurrentNode->pNext = pNext;
    }

    this->muiBufStartPos += this->mpCurrentNode->uiSize;
    this->mpCurrentNode = this->mpCurrentNode->pNext;
    this->mpCurBuf = this->mpCurrentNode->pMem;
    this->muiCurBufPos = 0;
    this->muiCurBufSize = this->mpCurrentNode->uiSize;
}

unsigned long long BUMemStream::SetPos(unsigned long long _uiPos) {}

void BUMemStream::Close() {
    this->mpCurBuf = 0x0;
    this->muiCurBufPos = 0;
    this->muiAccess = 0;
    BUMemStreamNode* pNext = 0;

    while (this->mpBufferNodes) {
        if (this->mbAllocated && this->mpBufferNodes->pMem) {
            delete this->mpBufferNodes->pMem;
        }

        pNext = this->mpBufferNodes->pNext;
        delete this->mpBufferNodes;
        this->mpBufferNodes = pNext;
    }

    this->mpBufferNodes = 0;
    this->mpCurrentNode = 0;
    this->muiCurrentNodePos = 0;
    this->muiNodeSize = 0;
    this->mbAllocated = 0;
}
