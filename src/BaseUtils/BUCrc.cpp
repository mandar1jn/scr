#include "BUCrc.h"

static unsigned int gpuiCrc32_table[0x100];
static unsigned long long gpuiCrc64_table[0x100];

static unsigned int CRCReflect(unsigned int _uiRef, unsigned int _uiCh) {
    return 0;
}

void BUCrcInitTable32() {
    unsigned int ulPolynomial = 0x04C11DB7;

    for (unsigned int i = 0; i <= 0xFF; i++) {
        gpuiCrc32_table[i] = CRCReflect(i, 8) << 24;
        for (unsigned int j = 0; j < 8; j++) {
            unsigned int xo;
            if (gpuiCrc32_table[i] & 0x80000000) {
                xo = ulPolynomial;
            } else {
                xo = 0;
            }
            gpuiCrc32_table[i] = (gpuiCrc32_table[i] << 1) ^ xo;
        }
        gpuiCrc32_table[i] = CRCReflect(gpuiCrc32_table[i], 32);
    }
}

unsigned int BUCRCGenerate(const char* _zString) {
    unsigned int result = 0xFFFFFFFF;

    for (int i = 0; _zString[i]; i++) {
        int idx = (result ^ _zString[i]) & 0xFF;
        result = (result >> 8) ^ gpuiCrc32_table[idx];
    }

    return result ^ 0xFFFFFFFF;
}

unsigned int BUCRCGenerate(const char* _zString, unsigned int _uiLen) {
    unsigned int result = 0xFFFFFFFF;

    while ((int)*_zString) {
        if (!_uiLen--)
            break;

        int idx = (result & 0xFF) ^ *_zString;
        _zString = &_zString[1];
        result = result >> 8 ^ gpuiCrc32_table[idx];
    }

    return result ^ 0xFFFFFFFF;
}

unsigned int BUCRCGenerate(const unsigned char*, unsigned int _uiSize) {
    return 0;
}

static unsigned long long CRCReflect64(unsigned long long _uiRef, unsigned int _uiCh) {
    return 0;
}

void BUCrcInitTable64() {
    unsigned long long ulPolynomial = 0x42F0E1EBA9EA3693;

    for (unsigned int i = 0; i <= 0xFF; i++) {
        gpuiCrc64_table[i] = CRCReflect64(ulPolynomial, 8) << 56;
        for (unsigned long long j = 0; j < 8; j++) {
            unsigned long long xo;
            if (gpuiCrc64_table[i] & 0x8000000000000000) {
                xo = ulPolynomial;
            } else {
                xo = 0;
            }
            gpuiCrc64_table[i] = (gpuiCrc64_table[i] << 1) ^ xo;
        }
        // gpuiCrc64_table[i] = CRCReflect64(gpuiCrc64_table[i], 64);
    }
}

void BUCrcInitTable() {
    BUCrcInitTable32();
    BUCrcInitTable64();
}
