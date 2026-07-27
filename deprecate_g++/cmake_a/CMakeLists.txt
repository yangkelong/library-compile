project(MY_LIB)
cmake_minimum_required(VERSION 3.5)
set(CMAKE_CXX_STANDARD 11)


add_library(myMath
  myMath.hpp
  myMath.cpp
)
