set(KLOGIN_HDR 
    include/logindialog.h
)

set(KLOGIN_SRC 
    src/logindialog.cpp
)

add_library(klogin SHARED ${KLOGIN_SRC} ${KLOGIN_HDR})

target_include_directories(klogin PUBLIC include)
target_link_libraries(klogin Qt5::Core Qt5::Gui Qt5::Widgets)