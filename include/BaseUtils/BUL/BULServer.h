#pragma once

#include "BUThread.h"

class BULServerBC {};

class BULServerImp : public BULServerBC {};

class BULServer : public BULServerImp {};

class BULServerThread : public BUThread {};
