#pragma once

#include "BUMatrix.h"

class BUMatrixAligned : public BUMatrix {
  public:
    BUMatrixAligned(bool) {}
    ~BUMatrixAligned() {}
    BUMatrixAligned& operator=(const BUMatrixAligned&) {}
};
