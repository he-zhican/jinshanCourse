set(KDEMO_HDR 
    include/mainwindow.h
    include/ui_mainwindow.h
)

set(KDEMO_SRC 
    src/mainwindow.cpp
    src/main.cpp
)

add_executable(kdemo WIN32
    ${KDEMO_SRC} 
    ${KDEMO_HDR}
)

target_include_directories(kdemo PUBLIC include)
target_link_libraries(kdemo klogin kpurchase Qt5::Core Qt5::Gui Qt5::Widgets)