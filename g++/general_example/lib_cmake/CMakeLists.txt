project(MY_LIB)
cmake_minimum_required(VERSION 3.5)
set(CMAKE_CXX_STANDARD 11)

# set(CMAKE_VERBOSE_MAKEFILE ON)
# add_library()的默认行为由全局变量 BUILD_SHARED_LIBS​ 控制, 未定义(默认状态)等同于 OFF，构建静态库
add_library(myMath
  ../src/myMath.hpp
  ../src/myMath.cpp
)

add_library(myMathStatic STATIC
  ../src/myMath.hpp
  ../src/myMath.cpp
)

add_library(myMathShared SHARED
  ../src/myMath.hpp
  ../src/myMath.cpp
)
target_compile_options(myMathShared PRIVATE -fPIC)


add_library(myMathWrapper               # 默认静态库 没有问题
  ../src/myMathWrapper.cpp
)


add_library(myMathWrapperStatic STATIC
  ../src/myMathWrapper.cpp
)


add_library(myMathWrapperShared SHARED
  ../src/myMathWrapper.cpp
)
# target_link_libraries(myMathWrapperShared PUBLIC myMath)  # error, myMath is not compiled with -fPIC
target_link_libraries(myMathWrapperShared PUBLIC myMathShared)  # fine


