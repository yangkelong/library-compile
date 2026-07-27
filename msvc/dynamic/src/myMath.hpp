#pragma once

#ifdef myMath_EXPORTS
#define MYMATH_API __declspec(dllexport)
#else
#define MYMATH_API __declspec(dllimport)
#endif

MYMATH_API int myAdd(int, int);
