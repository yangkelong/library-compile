# Reproduce / fix demo for "multiple definition of '_Unwind_Resume'"
# when a DLL and its consumer both link the MinGW runtime statically.

rm -f libdemo.dll libdemo.dll.a main.exe

echo "=== Case A: no dllexport -> reproduce the error ==="
# -static: libgcc/libstdc++ are linked statically into the DLL.
# No dllexport: MinGW exports ALL symbols, including _Unwind_Resume,
# so it lands in the import library libdemo.dll.a.
g++ -shared -static api.cpp -o libdemo.dll -Wl,--out-implib,libdemo.dll.a

# The exe also links the runtime statically and has its own _Unwind_Resume.
# Link against the import library by explicit path (same as CMake does):
# with -static, "-ldemo" would only search for a static libdemo.a.
if g++ -static main.cpp ./libdemo.dll.a -o main.exe; then
    echo "UNEXPECTED: link succeeded"
else
    echo ">>> reproduced: multiple definition of '_Unwind_Resume'"
fi

echo
echo "=== Case B: with dllexport -> fixed ==="
rm -f libdemo.dll libdemo.dll.a main.exe
g++ -shared -static -DDEMO_API_BUILD api.cpp -o libdemo.dll -Wl,--out-implib,libdemo.dll.a
g++ -static main.cpp ./libdemo.dll.a -o main.exe && ./main.exe

# 重复定义需要三个条件同时成立：

# DLL 引用了 _Unwind_Resume：代码里有异常处理（throw/try/catch）时，编译器生成的 unwind 代码会引用它，-static 链接器才从 libgcc_eh.a 中把它抽出来链进 DLL（静态库按需取成员，没引用就不会链入）；
# DLL 导出表包含它：没有 dllexport 时 MinGW"导出全部符号"，它跟着进了导入库；
# exe 也引用它：exe 里也有异常处理 + -static，自己那份 _Unwind_Resume 和导入库里那份撞车。