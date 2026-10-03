cmake_minimum_required(VERSION 4.3)
project(Matlabc__)

set(CMAKE_CXX_STANDARD 20)
include_directories(Matlabc++/Inc
)#头文件

file(GLOB_RECURSE SOURCES "Matlabc++/*.*")#源文件
add_executable(Matlabc__ main.cpp ${SOURCES})
