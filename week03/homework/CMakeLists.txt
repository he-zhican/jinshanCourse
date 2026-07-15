cmake_minimum_required(VERSION 3.10) 
project(KMemoryPool)                # 项目名称

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(vld)

# 添加可执行文件
add_executable(KMemoryPool main.cpp kmemorypool.cpp kmemoryblock.cpp)

#向工程添加多个特定头文件的搜索路径
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/vld/include
)

if(CMAKE_GENERATOR_PLATFORM STREQUAL "x64")
    set(LIB_DIR_SUFFIX "Win64")
elseif(CMAKE_GENERATOR_PLATFORM STREQUAL "Win32")
    set(LIB_DIR_SUFFIX "Win32")
endif()

set(VLD_LIB_PATH ${CMAKE_CURRENT_SOURCE_DIR}/vld/lib/${LIB_DIR_SUFFIX}/vld.lib)

#链接VLD的库文件
target_link_libraries(${PROJECT_NAME} PRIVATE ${VLD_LIB_PATH})