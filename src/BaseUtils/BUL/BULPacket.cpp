#include "BUL/BULPacket.h"

BULPacket::~BULPacket() {}

unsigned int BULPacket::GetPacketSize() const {
    return 0;
}

void BULPacket::GetPacket(char*, unsigned int) {}

void BULPacketWriter::AddMessage(unsigned int _uiMessageType, unsigned int _uiObjectID, const BULData* _pData,
  unsigned int _uiDataCount) {}

unsigned int BULPacketWriter::GetPacketSize() const {
    return 0;
}

void BULPacketWriter::GetPacket(char* _pPacketData, unsigned int _uiPacketDataSize) {}

void BULPacketReader::Copy(BULPacketReader* _pPacket) {}

bool BULPacketReader::AddPacket(char* _pData, unsigned int _uiDataSize, unsigned int* _puiReadSize) {}

void BULPacketReader::CheckMessageHeader(BULMessageHeader* _pHeader) {}

void BULPacketReader::GetMessage(unsigned int _uiMsgIdx, BULMessage& _message) {}

unsigned int BULPacketReader::GetBiggestMessageSize() {}

unsigned int BULPacketReader::GetPacketSize() const {
    return 0;
}

void BULPacketReader::GetPacket(char* _pPacketData, unsigned int _uiPacketDataSize) {}
