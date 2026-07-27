#pragma once
#include "myMath.hpp"

#ifdef myMathWrapper_EXPORTS
#define MYMATHWRAPPER_API __declspec(dllexport)
#else
#define MYMATHWRAPPER_API __declspec(dllimport)
#endif

MYMATHWRAPPER_API int myPrint(int a, int b);
