cmake_minimum_required(VERSION 3.20)
project(KargoTakip LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(kargo src/main.cpp)

enable_testing()
add_executable(testler tests/testler.cpp)
add_test(NAME testler COMMAND testler)
