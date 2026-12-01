cmake_minimum_required(VERSION 3.16)
project(gxde-dict VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Qml
    Quick
    QuickControls2
    QuickLayouts
    Network
    Multimedia
    DBus
    Concurrent
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(X11 REQUIRED x11 xext xtst)

qt_add_executable(gxde-dict
    main.cpp
    dictapi.cpp
    dictapi.h
    systembridge.cpp
    systembridge.h
    eventmonitor.cpp
    eventmonitor.h
    gxde-dict.qrc
)

target_include_directories(gxde-dict PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${X11_INCLUDE_DIRS}
)

target_link_libraries(gxde-dict PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::QuickLayouts
    Qt6::Network
    Qt6::Multimedia
    Qt6::DBus
    Qt6::Concurrent
    ${X11_LIBRARIES}
)

target_compile_definitions(gxde-dict PRIVATE ${X11_CFLAGS_OTHER})

include(GNUInstallDirs)

install(TARGETS gxde-dict DESTINATION ${CMAKE_INSTALL_BINDIR})

install(FILES images/gxde-dict.svg
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/scalable/apps
)

install(FILES gxde-dict.desktop
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/applications
)
