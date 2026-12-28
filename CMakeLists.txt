cmake_minimum_required(VERSION 3.21)
project(freesbee-logs VERSION 0.45.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
include(GNUInstallDirs)

# ---------------------------------------------------------------- Qt 6
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Qml Quick Concurrent)
qt_standard_project_setup(REQUIRES 6.5)

if(QT_KNOWN_POLICY_QTP0004)
    qt_policy(SET QTP0004 NEW)
endif()
if(QT_KNOWN_POLICY_QTP0005)
    qt_policy(SET QTP0005 NEW)
endif()

# ---------------------------------------------------------------- Core library
set(LOGS_CORE_SOURCES
    src/log_types.h
    src/log_parsers.h
    src/log_parsers.cpp
    src/backend/log_backend.h
    src/backend/demo_backend.h
    src/backend/demo_backend.cpp
)

if(CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")
    list(APPEND LOGS_CORE_SOURCES
        src/backend/freebsd_backend.h
        src/backend/freebsd_backend.cpp
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    list(APPEND LOGS_CORE_SOURCES
        src/backend/linux_backend.h
        src/backend/linux_backend.cpp
    )
endif()

add_library(logs_core STATIC ${LOGS_CORE_SOURCES})
target_include_directories(logs_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(logs_core PUBLIC Qt6::Core)

if(BUILD_TESTING)
    add_executable(test_logs tests/test_logs.cpp)
    target_link_libraries(test_logs PRIVATE logs_core)
    add_test(NAME logs_core COMMAND test_logs)
endif()

# ---------------------------------------------------------------- FreesbeeUI
if(NOT TARGET FreesbeeUI::FreesbeeUI)
    set(FREESBEE_GIT_REPOSITORY "https://github.com/freesbee-desktop/freesbee.git"
        CACHE STRING "Freesbee git repository")
    set(FREESBEE_GIT_TAG "v0.45.0"
        CACHE STRING "Freesbee branch or tag")

    include(FetchContent)
    FetchContent_Declare(freesbee
        GIT_REPOSITORY ${FREESBEE_GIT_REPOSITORY}
        GIT_TAG        ${FREESBEE_GIT_TAG}
    )
    FetchContent_MakeAvailable(freesbee)
endif()

# ---------------------------------------------------------------- Application
qt_add_executable(freesbee-logs
    src/main.cpp
    src/logs_controller.h
    src/logs_controller.cpp
)

set(LOGS_QML_FILES
    qml/Main.qml
    qml/LogsView.qml
    qml/AboutDialog.qml
)
foreach(_qml IN LISTS LOGS_QML_FILES)
    get_filename_component(_qml_name "${_qml}" NAME)
    set_source_files_properties("${_qml}" PROPERTIES QT_RESOURCE_ALIAS "${_qml_name}")
endforeach()

qt_add_qml_module(freesbee-logs
    URI Freesbee.Logs
    VERSION 1.0
    DEPENDENCIES TARGET FreesbeeUI TARGET Mahina
    QML_FILES ${LOGS_QML_FILES}
    RESOURCES
        assets/icons/freesbee-logs.svg
)

target_include_directories(freesbee-logs PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(freesbee-logs PRIVATE
    LOGS_VERSION="${PROJECT_VERSION}"
    LOGS_BUILD_TRANSLATIONS="${CMAKE_BINARY_DIR}/translations"
    LOGS_INSTALL_TRANSLATIONS="${CMAKE_INSTALL_FULL_DATADIR}/freesbee-logs/translations"
)

target_link_libraries(freesbee-logs PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::Concurrent
    FreesbeeUI::FreesbeeUI
    logs_core
)

add_subdirectory(translations)

# ---------------------------------------------------------------- Install
install(TARGETS freesbee-logs RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES freesbee-logs.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(FILES assets/icons/freesbee-logs.svg DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/docs/help/
        DESTINATION ${CMAKE_INSTALL_DATADIR}/freesbee/help)
