cmake_minimum_required(VERSION 3.16)
project(MidiCombo VERSION 0.0.3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
find_package(PkgConfig REQUIRED)
find_package(Threads REQUIRED)
pkg_check_modules(ALSA REQUIRED IMPORTED_TARGET alsa)

# Music theory core: no Qt, no ALSA, so it can be unit tested on its own.
add_library(midicombo_core STATIC
    src/Chord.cpp
    src/ChordDetector.cpp
    src/MidiFile.cpp
    src/MidiImport.cpp
    src/Progression.cpp
    src/Style.cpp
)
target_include_directories(midicombo_core PUBLIC src)
target_compile_options(midicombo_core PRIVATE -Wall -Wextra)

add_executable(midicombo
    src/main.cpp
    src/MidiEngine.cpp
    src/BandEngine.cpp
    src/HelpWindow.cpp
    src/MainWindow.cpp
    src/SongFile.cpp
    src/StyleEditor.cpp
    src/StyleFile.cpp
    src/Widgets.cpp
    icons/icons.qrc
)
target_compile_options(midicombo PRIVATE -Wall -Wextra)
target_link_libraries(midicombo PRIVATE midicombo_core Qt6::Widgets PkgConfig::ALSA Threads::Threads)

# Command line tool: MIDI file -> style file and song file
add_executable(midicombo-import
    src/ImportTool.cpp
    src/SongFile.cpp
    src/StyleFile.cpp
)
target_compile_definitions(midicombo-import PRIVATE MIDICOMBO_VERSION="${PROJECT_VERSION}")
target_compile_options(midicombo-import PRIVATE -Wall -Wextra)
target_link_libraries(midicombo-import PRIVATE midicombo_core Qt6::Core)

enable_testing()
add_executable(test_core tests/test_core.cpp)
target_link_libraries(test_core PRIVATE midicombo_core)
add_test(NAME core COMMAND test_core)

add_executable(test_import tests/test_import.cpp)
target_link_libraries(test_import PRIVATE midicombo_core)
add_test(NAME import COMMAND test_import)

add_executable(test_export tests/test_export.cpp src/BandEngine.cpp src/StyleFile.cpp)
target_include_directories(test_export PRIVATE src)
target_compile_definitions(test_export PRIVATE EXAMPLES_DIR="${CMAKE_SOURCE_DIR}/examples")
target_link_libraries(test_export PRIVATE midicombo_core Qt6::Core Threads::Threads)
add_test(NAME export COMMAND test_export)

add_executable(test_songs tests/test_songs.cpp src/SongFile.cpp)
target_include_directories(test_songs PRIVATE src)
target_link_libraries(test_songs PRIVATE Qt6::Core)
add_test(NAME songs COMMAND test_songs)

add_executable(test_styles tests/test_styles.cpp src/StyleFile.cpp)
target_compile_definitions(test_styles PRIVATE EXAMPLES_DIR="${CMAKE_SOURCE_DIR}/examples")
target_link_libraries(test_styles PRIVATE midicombo_core Qt6::Core)
add_test(NAME styles COMMAND test_styles)

install(TARGETS midicombo midicombo-import RUNTIME DESTINATION bin)
install(DIRECTORY examples/styles/ DESTINATION share/midicombo/styles)
install(DIRECTORY examples/classic/ DESTINATION share/midicombo/classic)
install(FILES icons/midicombo.desktop DESTINATION share/applications)
install(FILES icons/midicombo.svg DESTINATION share/icons/hicolor/scalable/apps)
foreach(size 16 24 32 48 64 128 256)
    install(FILES icons/midicombo-${size}.png DESTINATION share/icons/hicolor/${size}x${size}/apps
            RENAME midicombo.png)
endforeach()
install(FILES README.md syntax.md DESTINATION share/doc/midicombo)

# Debian package: ./make-deb.sh, or cpack -G DEB in a build configured with
# -DCMAKE_INSTALL_PREFIX=/usr.
set(CPACK_PACKAGE_NAME midicombo)
set(CPACK_PACKAGE_VENDOR "haleb")
set(CPACK_PACKAGE_CONTACT "Heiko Leberer <heiko@haleb.de>")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Background band that follows your chords via ALSA MIDI")
set(CPACK_PACKAGE_DESCRIPTION "MidiCombo plays drums, bass, piano, guitar and pad through the ALSA
sequencer, following a chord progression or the chords played on a MIDI
keyboard. Styles and songs are stored as XML and can be edited in the
built-in style editor; midicombo-import makes a style and a song from a
MIDI file. A General MIDI synthesizer such as FluidSynth is needed to
hear it.")
set(CPACK_STRIP_FILES ON)
set(CPACK_GENERATOR DEB)
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set(CPACK_DEBIAN_PACKAGE_SECTION sound)
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_RECOMMENDS "fluidsynth, fluid-soundfont-gm")
include(CPack)
