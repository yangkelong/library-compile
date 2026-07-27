

cd C:\msys64\home\yangkl\library-compile\msvc\dynamic  /  static
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release

.\build\Release\mainApp.exe
.\build\Release\mainWrapperApp.exe


// 静态库（add_library(... STATIC ...) → .lib），符号直接被拷贝进最终的可执行文件，链接器在链接期解析，不需要任何导入导出标记。

// 动态
产物在 build\Release\：

myMath.dll + myMath.lib（导入库）
myMathWrapper.dll + myMathWrapper.lib
mainApp.exe、mainWrapperApp.exe
关键点：
导出宏用了 CMake 的内置机制：编译 SHARED 目标时 CMake 会自动定义 <目标名>_EXPORTS，所以 myMath.hpp:3 检测 myMath_EXPORTS，无需手动 target_compile_definitions
DLL 间依赖：myMathWrapper.dll 链接 myMath.dll 时，MYMATH_API 自动展开为 dllimport，MYMATHWRAPPER_API 展开为 dllexport，互不冲突
运行时：DLL 与 exe 默认输出到同一目录，exe 启动时按 Windows DLL 搜索顺序能找到，无需拷贝


