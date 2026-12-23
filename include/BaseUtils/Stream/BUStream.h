#pragma once

enum BUStreamType_e {
    BUStreamType_File = 1,
    BUStreamType_Memory = 2,
    BUStreamType_Managed = 3,
};

class BUStream {
    class OffsetAndSize {
      public:
        unsigned int uiOffset;
        unsigned int uiSize;
    };

    class Ori {};

  public:
    BUStream() {}

    virtual ~BUStream();
    virtual bool Fail() const {
        return this->mbFailed;
    }
    virtual void* UpdateBuf(bool _bBlock, unsigned long long) = 0;
    virtual void FlushBuf(bool _bBlock) = 0;
    virtual void Close() = 0;
    virtual void SetPredictedOffsets(OffsetAndSize*, unsigned int);
    virtual unsigned long long SetPos(unsigned long long _uiPos) = 0;
    virtual unsigned int ReadNotInline(void* _pDest, unsigned int _uiSize);

    int ReadInt32BufEnd();
    short ReadInt16BufEnd();
    void Write32BufEnd(int _iVal);
    void Write16BufEnd(short _iVal);
    signed char ReadInt8NotInline();
    unsigned int ReadText(void* _pDest, unsigned int _uiSize);
    unsigned int WriteText(const void* _pData, unsigned int _uiSize);
    void Write8NotInline(signed char _iVal);
    unsigned int WriteNotInline(const void* _pData, unsigned int _uiSize);

    signed char ReadInt8() {}
    unsigned short Read16() {}
    int ReadInt32() {}
    float ReadFloat() {}
    void Write32(int) {}
    void UpdateSize() {}
    unsigned long long GetPos() const;
    unsigned long long SetPos(unsigned long long, Ori);

  protected:
    unsigned long long muiSize;
    unsigned long long muiBufStartPos;
    char* mpCurBuf;
    unsigned int muiCurBufSize;
    unsigned int muiCurBufPos;
    unsigned short muiAccess;
    unsigned short muiText;
    BUStreamType_e mType;
    bool mbFailed;

    static void (*FailCallback)();
};
