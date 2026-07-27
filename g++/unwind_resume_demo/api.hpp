#pragma once

// When building the DLL with -DDEMO_API_BUILD, only safeDivide is exported.
// Without it, MinGW falls back to "export all symbols", which also leaks
// _Unwind_Resume from the statically linked libgcc_eh.a.
#ifdef DEMO_API_BUILD
#    define DEMO_API __declspec(dllexport)
#else
#    define DEMO_API
#endif

DEMO_API double safeDivide(double a, double b);
