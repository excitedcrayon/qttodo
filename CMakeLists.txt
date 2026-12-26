cmake_minimum_required(VERSION 3.19)
project(Todo LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Todo
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    TaskManager.cpp
    TaskManager.h
)

set_target_properties(Todo PROPERTIES AUTORCC ON)

target_sources(Todo
    PRIVATE
        resources.qrc
)

target_link_libraries(Todo
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS Todo
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Todo
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
