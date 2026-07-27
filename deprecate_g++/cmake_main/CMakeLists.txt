project(app)
cmake_minimum_required(VERSION 3.5)
set(CMAKE_CXX_STANDARD 11)


# set(myMath_lib D:/yangkelong/program_study/c++/compile_lib/g++/cmake_a/build/libmyMath.a)
# set(myMath_lib ${CMAKE_SOURCE_DIR}/../cmake_a/build/libmyMath.a)
# set(myMath_lib ${CMAKE_SOURCE_DIR}/../cmake_so/build/libmyMath.dll)
set(myMath_lib ./../cmake_so/build/libmyMath.dll)  # 找不到动态库！！！
# find_library(myMath_lib NAMES myMath PATHS ${CMAKE_SOURCE_DIR}/../cmake_so/build)
# 添加头文件路径
message("myMath_lib:" ${myMath_lib})

add_executable(main main.cpp)
target_link_libraries(main ${myMath_lib})
# target_include_directories(main PRIVATE ../cmake_a)
include_directories(../cmake_a)