#include "Stream/BUStream.h"

void (*BUStream::FailCallback)();

BUStream::~BUStream() {}

int BUStream::ReadInt32BufEnd() {
    if (this->muiCurBufSize == this->muiCurBufPos) {
        this->UpdateBuf(true, -1);

        if (this->muiCurBufSize - this->muiCurBufPos >= 4) {
            signed int iVal = *(signed int*)&this->mpCurBuf[this->muiCurBufPos];
            this->muiCurBufPos += 4;
            return iVal;
        }

        this->mbFailed = true;
        return 0;
    }
    signed int i1;

    if (this->muiCurBufSize - this->muiCurBufPos >= 2) {
        i1 = *(signed short*)&this->mpCurBuf[this->muiCurBufPos];
        this->muiCurBufPos += 2;

        if (this->muiCurBufSize == this->muiCurBufPos) {
            this->UpdateBuf(false, -1);
        }

    } else {
        i1 = this->ReadInt16BufEnd();
    }

    if (this->muiCurBufSize - this->muiCurBufPos >= 2) {
        i1 = *(signed short*)&this->mpCurBuf[this->muiCurBufPos];
        this->muiCurBufPos += 2;

        if (this->muiCurBufSize == this->muiCurBufPos) {
            this->UpdateBuf(false, -1);
        }

        return i1;
    } else {
        return i1 | this->ReadInt16BufEnd() << 16;
    }
}

short BUStream::ReadInt16BufEnd() {
    if (this->muiCurBufSize == this->muiCurBufPos) {
        this->UpdateBuf(true, -1);

        if (this->muiCurBufSize - this->muiCurBufPos >= 2) {
            signed short iVal = *(signed short*)&this->mpCurBuf[muiCurBufSize];
            muiCurBufSize += 2;
            return iVal;
        }

        this->mbFailed = true;
        return 0;
    }
    signed short i1;

    if (this->muiCurBufSize - this->muiCurBufPos > 1) {
        i1 = *(signed char*)&this->mpCurBuf[muiCurBufPos];
        muiCurBufPos += 1;
    } else {
        i1 = this->ReadInt8NotInline();
    }

    if (this->muiCurBufSize - this->muiCurBufPos > 1) {
        i1 |= *(signed char*)&this->mpCurBuf[muiCurBufPos] << 8;
        muiCurBufPos += 2;

        return i1;
    } else {
        return i1 | this->ReadInt8NotInline() << 8;
    }
}

void BUStream::Write32BufEnd(int _iVal) {}

void BUStream::Write16BufEnd(short _iVal) {}

typedef signed char int8;

signed char BUStream::ReadInt8NotInline() {
    if (this->muiCurBufSize - this->muiCurBufPos == 1) {
        int8 iVal = this->mpCurBuf[this->muiCurBufPos];
        this->muiCurBufPos++;
        this->UpdateBuf(false, -1);
        return iVal;
    }

    this->UpdateBuf(true, -1);

    if (this->muiCurBufSize - this->muiCurBufPos >= 1) {
        int8 iVal = this->mpCurBuf[this->muiCurBufPos];
        this->muiCurBufPos++;
        return iVal;
    } else {
        this->mbFailed = true;
        return 0;
    }
}

unsigned int BUStream::ReadText(void* _pDest, unsigned int _uiSize) {
    if (this->muiCurBufSize == this->muiCurBufPos) {
        this->UpdateBuf(true, -1);
    }

    char* pDest = (char*)_pDest;

    for (unsigned int i = 0; i < _uiSize; i++) {
        char srcChar;

        if (this->muiCurBufSize - this->muiCurBufPos > 1) {
            srcChar = this->mpCurBuf[this->muiCurBufPos++];
            // this->muiCurBufPos++;
        } else {
            srcChar = this->ReadInt8NotInline();
        }

        if (srcChar != '\r') {
            *pDest = srcChar;
            pDest++;
        }
    }

    return pDest - (char*)_pDest;
}

void BUStream::SetPredictedOffsets(BUStream::OffsetAndSize*, unsigned int) {}

unsigned int BUStream::ReadNotInline(void* _pDest, unsigned int _uiSize) {}

unsigned int BUStream::WriteText(const void* _pData, unsigned int _uiSize) {}

void BUStream::Write8NotInline(signed char _iVal) {}

unsigned int BUStream::WriteNotInline(const void* _pData, unsigned int _uiSize) {}
