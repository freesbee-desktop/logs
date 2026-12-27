# Translations: one Qt Linguist file per language
# (translations/freesbee-logs_<lang>.ts), compiled to .qm files that
# freesbee-logs loads at startup. Needs Qt LinguistTools (qt6-tools on
# FreeBSD); without it, the app builds in English only.
#
# To refresh strings after editing sources:
#   cmake --build build --target logs_update_translations

find_package(Qt6 6.7 QUIET COMPONENTS LinguistTools)
if(NOT Qt6LinguistTools_FOUND)
    message(STATUS "freesbee-logs: Qt LinguistTools (6.7+) NOT found, building without translations")
    return()
endif()

set(logs_ts_files
    ${CMAKE_CURRENT_SOURCE_DIR}/freesbee-logs_pt_BR.ts
)

# Both backends, whichever system this runs on: logs_core compiles only the
# current one, and the FreeBSD messages must not vanish from the .ts when it
# is refreshed on Linux (or the Linux ones on FreeBSD).
qt_add_lupdate(
    SOURCE_TARGETS logs_core freesbee-logs
    SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/backend/freebsd_backend.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/backend/linux_backend.cpp
    TS_FILES ${logs_ts_files}
    NO_GLOBAL_TARGET
    LUPDATE_TARGET logs_update_translations
    OPTIONS -no-obsolete -locations relative
)

qt_add_lrelease(
    TS_FILES ${logs_ts_files}
    QM_FILES_OUTPUT_VARIABLE logs_qm_files
    OPTIONS -silent
)

set_source_files_properties(${logs_qm_files} PROPERTIES GENERATED TRUE)
add_custom_target(logs_translations ALL DEPENDS ${logs_qm_files})
foreach(qm IN LISTS logs_qm_files)
    get_filename_component(name ${qm} NAME)
    add_custom_command(TARGET logs_translations POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${qm} ${CMAKE_BINARY_DIR}/translations/${name})
endforeach()

install(FILES ${logs_qm_files}
    DESTINATION ${CMAKE_INSTALL_DATADIR}/freesbee-logs/translations)
