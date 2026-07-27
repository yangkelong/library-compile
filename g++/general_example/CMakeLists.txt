project(app)
cmake_minimum_required(VERSION 3.5)
set(CMAKE_CXX_STANDARD 11)

add_executable(main ./src/main.cpp)
target_include_directories(main PRIVATE ${CMAKE_SOURCE_DIR}/src)

# set(myMath_path ${CMAKE_SOURCE_DIR}/lib_cmake/build)
# find_library(myMath NAMES myMath PATHS ${myMath_path})
# message("myMath:" ${myMath})
# target_link_libraries(main ${myMath})
target_link_libraries(main PUBLIC ${CMAKE_SOURCE_DIR}/lib_cmake/build/libmyMath.a)


add_executable(mainWrapper ./src/mainWrapper.cpp)
target_include_directories(mainWrapper PRIVATE ${CMAKE_SOURCE_DIR}/src)
# 静态库链接顺序敏感：依赖方(wrapper)在前，被依赖方(myMath)在后
# 顺序写反会报 undefined reference to `myAdd'
## fine
target_link_libraries(mainWrapper PUBLIC
    ${CMAKE_SOURCE_DIR}/lib_cmake/build/libmyMathWrapperStatic.a
    ${CMAKE_SOURCE_DIR}/lib_cmake/build/libmyMath.a
)
## error
# target_link_libraries(mainWrapper PUBLIC
#     ${CMAKE_SOURCE_DIR}/lib_cmake/build/libmyMath.a
#     ${CMAKE_SOURCE_DIR}/lib_cmake/build/libmyMathWrapperStatic.a
# )
## fine
# target_link_libraries(mainWrapper PUBLIC
#     ${CMAKE_SOURCE_DIR}/lib_cmake/build/libmyMathShared.so
#     ${CMAKE_SOURCE_DIR}/lib_cmake/build/libmyMathWrapperShared.so
# )
## fine
# target_link_libraries(mainWrapper PUBLIC
#     ${CMAKE_SOURCE_DIR}/lib_cmake/build/libmyMathWrapperShared.so
#     ${CMAKE_SOURCE_DIR}/lib_cmake/build/libmyMathShared.so
# )

