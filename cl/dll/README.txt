cl /EHsc /I. /LD myMath.cpp myMath.def /FeMyMath.dll
cl /EHsc /I. main.cpp MyMath.lib /FeMyMathTest.exe
./MyMathTest.exe