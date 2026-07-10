cmake_minimum_required(VERSION 3.16)
project(cards LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SFML_GRAPHICS REQUIRED IMPORTED_TARGET sfml-graphics)
pkg_check_modules(SFML_WINDOW REQUIRED IMPORTED_TARGET sfml-window)
pkg_check_modules(SFML_SYSTEM REQUIRED IMPORTED_TARGET sfml-system)

add_executable(blackjack
    blackjack.cpp
    cards.cpp
    renderer.cpp
)

target_compile_features(blackjack PRIVATE cxx_std_23)
target_include_directories(blackjack PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(blackjack PRIVATE
    PkgConfig::SFML_GRAPHICS
    PkgConfig::SFML_WINDOW
    PkgConfig::SFML_SYSTEM
)

# Make the font assets available when running from the build tree.
file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/fonts"
     DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/cards")
