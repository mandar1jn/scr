#pragma once

class BULPacketHeader {
  public:
    unsigned int uiMagicNumber;
    unsigned int uiPacketType;
    unsigned int uiPacketSize;
    unsigned int uiMessageCount;
};

class BULMessageHeader {
  public:
    unsigned int uiMagicNumber;
    unsigned int uiMessageType;
    unsigned int uiObjectID;
    unsigned int uiDataSize;
};

class BULMessage {
  public:
    BULMessageHeader messageHeader;
    unsigned char* pData;
};

class BULData {
  public:
    BULData() {}

  private:
    unsigned int muiSize;
    void* mpData;
};

class BULPacket {
  public:
    virtual ~BULPacket();
    virtual unsigned int GetPacketSize() const;
    virtual void GetPacket(char* _pPacketData, unsigned int _uiPacketDataSize);

    BULPacket() {}
};

class BULPacketWriter : public BULPacket {
  public:
    void AddMessage(unsigned int _uiMessageType, unsigned int _uiObjectID, const BULData* _pData, unsigned int _uiDataCount);

    unsigned int GetPacketSize() const;
    void GetPacket(char* _pPacketData, unsigned int _uiPacketDataSize);

    ~BULPacketWriter() {}

  private:
    BULPacketHeader mPacketHeader;
    // BUMemStream* mpMemStream;
    unsigned int muiReadPos;
};

class BULPacketReader : public BULPacket {
  public:
    void Copy(BULPacketReader* _pPacket);
    bool AddPacket(char* _pData, unsigned int _uiDataSize, unsigned int* _puiReadSize);
    void CheckMessageHeader(BULMessageHeader* _pHeader);
    void GetMessage(unsigned int _uiMsgIdx, BULMessage& _message);
    unsigned int GetBiggestMessageSize();

    unsigned int GetPacketSize() const;
    void GetPacket(char* _pPacketData, unsigned int _uiPacketDataSize);

    BULPacketReader() {}

    void Reset() {}

    bool IsComplete() {}

  private:
    BULPacketHeader mPacketHeader;
    char* mpData;
    unsigned int muiDataSize;
    unsigned int muiCurDataSize;
};
