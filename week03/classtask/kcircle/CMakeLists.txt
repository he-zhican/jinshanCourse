cmake_minimum_required(VERSION 3.10) 
project(circleProject)                # 项目名称

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加可执行文件
add_executable(circle_app main.cpp kcircle.cpp)

# 包含当前目录（为了找到 kcircle.h）
target_include_directories(circle_app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})