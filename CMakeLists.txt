cmake_minimum_required(VERSION 3.16)

project(ResumeEditor VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network PrintSupport Gui GuiPrivate)

qt_standard_project_setup(REQUIRES 6.10)

# Content of downloaded design from Figma to Qt or similar
if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

qt_add_executable(appResumeEditor
    main.cpp
)

qt_add_qml_module(appResumeEditor
    URI ResumeEditor
    QML_FILES
        Main.qml
    SOURCES
        DocxReader.cpp
        DocxReader.h
        EditListModel.cpp
        EditListModel.h
        GeminiClient.cpp
        GeminiClient.h
        PdfExporter.cpp
        PdfExporter.h
        ResumeController.cpp
        ResumeController.h
)

set_target_properties(appResumeEditor PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appResumeEditor PRIVATE
    Qt6::Quick
    Qt6::Network
    Qt6::PrintSupport
    Qt6::Gui
    Qt6::GuiPrivate
)

install(TARGETS appResumeEditor
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)