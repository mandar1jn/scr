#pragma once

int __fpclassifyf(float x) {}

int __signbitd(double x) { return *((int *)&x) & (1 << 31); }

int __fpclassifyd(double x) {}
