cmake_minimum_required(VERSION 3.10)  #cmake版本最低3.10

project(mathstaticlibrarytest)  #添加当前项目名称

add_executable(${PROJECT_NAME})

#向工程添加源码
target_sources(${PROJECT_NAME} PRIVATE
    main.cpp
)

#向工程添加多个特定头文件的搜索路径——   -I参数
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../mathstaticlibrary
)


target_link_libraries(${PROJECT_NAME} PRIVATE
    mathstaticlibrary)
