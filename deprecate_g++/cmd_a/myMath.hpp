#pragma once
#ifdef MYMATH_EXPORTS
    #define MYMATH_API __declspec(dllexport)
#else
    #define MYMATH_API __declspec(dllimport)
#endif
int myAdd(int ,int );


