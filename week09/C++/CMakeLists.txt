cmake_minimum_required(VERSION 3.15)
project(OfficeAddin LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_definitions(
    _ATL_DLL
    _USRDLL
    OfficeAddin_EXPORTS
    UNICODE   
    _UNICODE 
    )

add_library(OfficeTLB INTERFACE)

set(MIDL_OUTPUTS
    ${CMAKE_CURRENT_BINARY_DIR}/OfficeAddin_i.c
    ${CMAKE_CURRENT_BINARY_DIR}/OfficeAddin_i.h
    ${CMAKE_CURRENT_BINARY_DIR}/OfficeAddin.tlb
)

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(MIDL_EXECUTABLE "C:/Program Files (x86)/Windows Kits/10/bin/10.0.22621.0/x64/midl.exe")
else()
    set(MIDL_EXECUTABLE "C:/Program Files (x86)/Windows Kits/10/bin/10.0.22621.0/x86/midl.exe")
endif()

add_custom_command(
    OUTPUT ${MIDL_OUTPUTS}
    COMMAND ${MIDL_EXECUTABLE} /nologo /target NT60
                    /tlb "${CMAKE_CURRENT_BINARY_DIR}/OfficeAddin.tlb" 
                    /h "${CMAKE_CURRENT_BINARY_DIR}/OfficeAddin_i.h" 
                    /iid "${CMAKE_CURRENT_BINARY_DIR}/OfficeAddin_i.c" 
                    /no_def_idl   
                    "${CMAKE_CURRENT_SOURCE_DIR}/src/OfficeAddin.idl"
    DEPENDS src/OfficeAddin.idl
    COMMENT "Generating COM interface files"
)

set(SRC_FILES
    src/resource.h
    src/targetver.h
    src/framework.h
    src/pch.h
    src/OfficeAddin.cpp
    src/dllmain.cpp
    src/connect.cpp
    src/pch.h
    src/pch.cpp
    src/OfficeAddin.def
    src/OfficeAddin.rc
    src/OfficeAddin.rgs
    src/connect.rgs
)

add_library(${PROJECT_NAME} SHARED ${SRC_FILES} ${MIDL_OUTPUTS})

target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

target_link_libraries(${PROJECT_NAME} PRIVATE
    OfficeTLB
    ${ATL_LIBRARIES}
    ole32.lib oleaut32.lib advapi32.lib uuid.lib rpcrt4.lib atls.lib
)

set_source_files_properties(
    src/OfficeAddin.rc 
    PROPERTIES 
    VS_TOOL_OVERRIDE "ResourceCompileWithAtl"
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/pdb"
)

add_custom_target(register
    COMMAND regsvr32 /s "$<TARGET_FILE:OfficeAddin>"
    DEPENDS OfficeAddin
    COMMENT "Register OfficeAddin DLL"
)