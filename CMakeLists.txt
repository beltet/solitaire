cmake_minimum_required(VERSION 3.16)
project(Solitaire VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Sanitizer support (optional)
option(ENABLE_SANITIZER "Enable AddressSanitizer + UBSan for debugging" OFF)
if(ENABLE_SANITIZER)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address,undefined -fno-omit-frame-pointer")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address,undefined")
endif()

find_package(Qt6 REQUIRED COMPONENTS Widgets Test Core Gui LinguistTools)
qt_standard_project_setup()

# ---- Qt Resources ----
qt_add_resources(SOLITAIRE_RESOURCES resources/icons.qrc)
qt_add_resources(DECK_RESOURCES resources/deck.qrc)

# ---- Translations ----
qt_add_translation(QM_FILES translations/solitaire_sv.ts)
# Generate build-tree QRC via configure_file (configure-time @QM_FILES@ substitution).
# The generated QRC references the build-tree QM file path; no source-tree writes.
configure_file(translations.qrc.in "${CMAKE_CURRENT_BINARY_DIR}/translations_qrc.qrc" @ONLY)
add_custom_target(gen_translations_qrc ALL DEPENDS "${QM_FILES}" "${CMAKE_CURRENT_BINARY_DIR}/translations_qrc.qrc")
qt_add_resources(TRANSLATION_RESOURCES "${CMAKE_CURRENT_BINARY_DIR}/translations_qrc.qrc")

# ---- Main executable ----
qt_add_executable(Solitaire
    src/main.cpp
    src/engine/GameEngine.cpp
    src/engine/Scorer.cpp
    src/gui/GameWindow.cpp
    src/gui/CardPainter.cpp
    ${SOLITAIRE_RESOURCES}
    ${DECK_RESOURCES}
    ${TRANSLATION_RESOURCES}
)

target_include_directories(Solitaire PRIVATE src src/engine src/gui)

target_link_libraries(Solitaire PRIVATE
    Qt6::Widgets Qt6::Core Qt6::Gui
)

# ---- Tests ----
enable_testing()

# ---- Compile-time roots for test isolation ----
# PROJECT_TEST_ROOT  = absolute canonical path to source tree (used by test code)
# TEST_SETTINGS_ROOT = absolute path to binary build dir (unique per-process settings)
set(PROJECT_TEST_ROOT "${CMAKE_SOURCE_DIR}" CACHE STRING "Absolute source-tree root" FORCE)
set(TEST_SETTINGS_ROOT "${CMAKE_BINARY_DIR}" CACHE STRING "Absolute binary root for test settings" FORCE)

add_executable(test_engine
    tests/test_engine.cpp
    src/engine/GameEngine.cpp
    src/engine/Scorer.cpp
    ${SOLITAIRE_RESOURCES}
    ${DECK_RESOURCES}
)
target_include_directories(test_engine PRIVATE src src/engine src/gui)
target_link_libraries(test_engine PRIVATE Qt6::Widgets Qt6::Core Qt6::Gui Qt6::Test)
target_compile_definitions(test_engine PRIVATE
    PROJECT_TEST_ROOT="${PROJECT_TEST_ROOT}"
    TEST_SETTINGS_ROOT="${CMAKE_BINARY_DIR}"
)
add_test(NAME test_engine COMMAND test_engine)
set_tests_properties(test_engine PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;XDG_CONFIG_HOME=${CMAKE_BINARY_DIR}/test-settings;XDG_DATA_HOME=${CMAKE_BINARY_DIR}/test-settings;XDG_RUNTIME_DIR=${CMAKE_BINARY_DIR}/test-settings;TMPDIR=${CMAKE_BINARY_DIR}/test-settings"
)

add_executable(test_gui
    tests/test_gui.cpp
    src/gui/GameWindow.cpp
    src/engine/GameEngine.cpp
    src/engine/Scorer.cpp
    src/gui/CardPainter.cpp
    ${SOLITAIRE_RESOURCES}
    ${DECK_RESOURCES}
    ${TRANSLATION_RESOURCES}
)
target_include_directories(test_gui PRIVATE src src/engine src/gui)
target_link_libraries(test_gui PRIVATE Qt6::Widgets Qt6::Core Qt6::Gui Qt6::Test)
target_compile_definitions(test_gui PRIVATE
    PROJECT_TEST_ROOT="${PROJECT_TEST_ROOT}"
    TEST_SETTINGS_ROOT="${CMAKE_BINARY_DIR}"
)
add_test(NAME test_gui COMMAND test_gui)
set_tests_properties(test_gui PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;XDG_CONFIG_HOME=${CMAKE_BINARY_DIR}/test-settings;XDG_DATA_HOME=${CMAKE_BINARY_DIR}/test-settings;XDG_RUNTIME_DIR=${CMAKE_BINARY_DIR}/test-settings;TMPDIR=${CMAKE_BINARY_DIR}/test-settings"
)

add_executable(test_pip_count
    tests/test_pip_count.cpp
    src/gui/CardPainter.cpp
    src/engine/GameEngine.cpp
    ${DECK_RESOURCES}
)
target_include_directories(test_pip_count PRIVATE src src/engine src/gui)
target_link_libraries(test_pip_count PRIVATE Qt6::Widgets Qt6::Core Qt6::Gui Qt6::Test)
add_test(NAME test_pip_count COMMAND test_pip_count)
set_tests_properties(test_pip_count PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

# ---- Art generation tools (project-local, not installed) ----
add_executable(icon_gen tools/icon_gen.cpp)
target_link_libraries(icon_gen PRIVATE Qt6::Widgets Qt6::Core Qt6::Gui)

add_executable(atlas_gen
    tools/atlas_gen.cpp
    src/gui/CardPainter.cpp
    src/engine/GameEngine.cpp
    ${DECK_RESOURCES}
)
target_include_directories(atlas_gen PRIVATE src src/engine src/gui)
target_link_libraries(atlas_gen PRIVATE Qt6::Widgets Qt6::Core Qt6::Gui)

# ---- Install rules ----
include(GNUInstallDirs)

install(TARGETS Solitaire
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Install embedded translations
install(FILES ${QM_FILES} DESTINATION ${CMAKE_INSTALL_DATADIR}/solitaire/translations)

# Install desktop file
install(FILES solitaire.desktop DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/applications)

# Install icons to hicolor theme
install(FILES src/icon_16.png DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/16x16/apps RENAME solitaire.png)
install(FILES src/icon_32.png DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/32x32/apps RENAME solitaire.png)
install(FILES src/icon_48.png DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/48x48/apps RENAME solitaire.png)
install(FILES src/icon_64.png DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/64x64/apps RENAME solitaire.png)
install(FILES src/icon_128.png DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/128x128/apps RENAME solitaire.png)
install(FILES src/icon_256.png DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/256x256/apps RENAME solitaire.png)
