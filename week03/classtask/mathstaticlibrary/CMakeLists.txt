cmake_minimum_required(VERSION 3.10)  #cmake版本最低3.10

project(mathstaticlibrary)  #添加当前项目名称

#默认生成静态库
add_library(${PROJECT_NAME} STATIC)

#向工程添加源码
target_sources(${PROJECT_NAME} PRIVATE
    mathstaticlibrary.h
    mathstaticlibrary.cpp
)
