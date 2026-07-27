cmake_minimum_required(VERSION 3.16)

project(msvcDemoDynamic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /EHsc /utf-8)
endif()

# Core shared library: myMath.dll + myMath.lib (import library)
add_library(myMath SHARED src/myMath.cpp)
target_include_directories(myMath PUBLIC src)

# Wrapper shared library: myMathWrapper.dll, depends on myMath.dll
add_library(myMathWrapper SHARED src/myMathWrapper.cpp)
target_link_libraries(myMathWrapper PUBLIC myMath)

# Executable: uses myMath.dll
add_executable(mainApp src/main.cpp)
target_link_libraries(mainApp PRIVATE myMath)

# Executable: uses myMathWrapper.dll
add_executable(mainWrapperApp src/mainWrapper.cpp)
target_link_libraries(mainWrapperApp PRIVATE myMathWrapper)
