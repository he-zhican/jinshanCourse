set(KPURCHASE_HDR 
    include/purchasedialog.h
)

set(KPURCHASE_SRC 
    src/purchasedialog.cpp
)

add_library(kpurchase STATIC ${KPURCHASE_SRC} ${KPURCHASE_HDR})

target_include_directories(kpurchase PUBLIC include)
target_link_libraries(kpurchase Qt5::Core Qt5::Gui Qt5::Widgets)