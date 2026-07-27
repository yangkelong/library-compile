
cl /EHsc /c myMath.cpp
lib /OUT:myMath.lib myMath.obj
cl /EHsc /I. main.cpp myMath.lib /FeMyMathTest.exe
./MyMathTest.exe
