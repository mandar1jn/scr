#include "BUL/wii/BULWii.h"

char* LINK4WIIErrorMessage[13] = {
    "HIO2Init() failed, error no(%d).\n",
    "HIO2EnumDevices() failed, error no(%d).\n",
    "HIO2Open() failed, error no(%d).\n",
    "HIO2ReadMailbox() failed, error no(%d).\n",
    "HIO2WriteMailbox() failed, error no(%d).\n",
    "HIO2Read() failed, error no(%d).\n",
    "HIO2Write() failed, error no(%d).\n",
    "HIO2ReadAsync() failed, error no(%d).\n",
    "HIO2WriteAsync() failed, error no(%d).\n",
    "HIO2ReadStatus() failed, error no(%d).\n",
    "EXI-USB not find.\n",
    "EXI-USB disconnect.\n",
    "Data received is corrupted.\n",
};
