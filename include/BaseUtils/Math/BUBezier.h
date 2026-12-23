#pragma once

#include "Math/BUVector3.h"

void BUBezierInterpolate(BUVector3& _result, const BUVector3& _p0, const BUVector3& _p1, const BUVector3& _p2,
  const BUVector3& _p3, float _fS);
void BUBezierInterpolateDerivate(BUVector3& _result, const BUVector3& _p0, const BUVector3& _p1, const BUVector3& _p2,
  const BUVector3& _p3, float _fS);
