
mkdir build && cd build
rm -rf *
g++ -fPIC -shared -o libmyMath.so ../../src/myMath.cpp
g++ -shared -o libmyMath.so ../../src/myMath.cpp                // 报错!!!

g++ 无法直接生成 .a，g++负责编译，ar负责打包
g++ -c ../../src/myMath.cpp -o myMath.o  &&  ar rcs libmyMath.a myMath.o
g++ -fPIC -c ../../src/myMath.cpp -o myMath.o  &&  ar rcs libmyMath.a myMath.o


<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< PIC 问题 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
// a库编译为静态库时,b库编译为动态库,b库依赖a库,如果a库没有开启 -fPIC, b库编译报错
g++ -c ../../src/myMath.cpp -o myMath.o  &&  ar rcs libmyMath.a myMath.o
g++ -fPIC -shared -o libmyMathWrapper.so ../../src/myMathWrapper.cpp libmyMath.a
或者
g++ -fPIC -shared -o libmyMathWrapper.so ../../src/myMathWrapper.cpp -L. -Wl,-Bstatic -lmyMath -Wl,-Bdynamic

// 报错如下
/usr/bin/ld: ./libmyMath.a(myMath.o): warning: relocation against `_ZSt4cout@@GLIBCXX_3.4' in read-only section `.text'
/usr/bin/ld: ./libmyMath.a(myMath.o): relocation R_X86_64_PC32 against symbol `_ZSt4cout@@GLIBCXX_3.4' can not be used when making a shared object; recompile with -fPIC
/usr/bin/ld: final link failed: bad value
collect2: error: ld returned 1 exit status
<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< PIC 问题 >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>


//  myMathWrapper 编译为静态库
g++ -c ../../src/myMathWrapper.cpp -o myMathWrapper.o  &&  ar rcs libmyMathWrapper.a myMathWrapper.o
g++ ../../src/mainWrapper.cpp -I./../../include -L. -Wl,-Bstatic -lmyMathWrapper -Wl,-Bdynamic -lmyMath

mainWrapper.cpp (主程序)
    ↓ 调用
myMathWrapper.cpp → libmyMathWrapper.a (静态库)
    ↓ 调用
myMath 的函数 → libmyMath.so (动态库)



<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< __declspec(dllexport)    __declspec(dllimport) >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
g++ -fPIC -shared -o libmyMath.so ../../src/myMath.cpp -static-libgcc    -static-libstdc++


g++ ../../src/main.cpp -static-libgcc -static-libstdc++ -lmyMath

