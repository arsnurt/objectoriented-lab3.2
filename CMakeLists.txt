cmake_minimum_required(VERSION 3.19)
project(Lab3_2 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()
qt_add_executable(Lab3_2ModelTest
    numbersmodel_test.cpp
    numbersmodel.h
)

target_link_libraries(Lab3_2ModelTest PRIVATE Qt::Core)

qt_add_executable(Lab3_2
    WIN32 MACOSX_BUNDLE
    main.cpp
    widget.cpp
    widget.h
    numbersmodel.h

)

target_link_libraries(Lab3_2
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS Lab3_2
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Lab3_2
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
