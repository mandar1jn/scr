#pragma once

#ifdef __cplusplus
extern "C" {
#endif

unsigned short tfbPortalAlgorithms_UpdateCcittCrc16(unsigned short crc16, unsigned char byte);
unsigned short tfbPortalAlgorithms_ComputeCcittCrc16(void* data, unsigned int bytes);
int tfbPortalAlgorithms_IsAccessControlBlock(unsigned int blockIndex);
int tfbPortalAlgorithms_ShouldEncryptBlock(unsigned int blockIndex);
void tfbPortalAlgorithms_EncryptTagBlock(unsigned char* blockData, unsigned int blockIndex, const unsigned char* tagBlocks0and1);
void tfbPortalAlgorithms_DecryptTagBlock(unsigned char* blockData, unsigned int blockIndex, const unsigned char* tagBlocks0and1);
void tfbPortalAlgorithms_ComputeMD5(unsigned char* md5out, void* bytesIn, unsigned int size);
void tfbPortalAlgorithms_EncryptAES128ECB(const unsigned char* key, const unsigned char* plainTextIn,
  unsigned char* cipherTextOut);
void tfbPortalAlgorithms_DecryptAES128ECB(const unsigned char* key, const unsigned char* cipherTextIn,
  unsigned char* plainTextOut);

// Why in all hells is this globally linked? It's never used anywhere else.
extern const unsigned long Te2[256];

#ifdef __cplusplus
}
#endif

class tfbPortalAlgorithms_MD5Action {
  public:
    unsigned char k;
    unsigned int i;
};
