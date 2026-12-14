cmake_minimum_required(VERSION 3.10)

project(Saper)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2 COMPONENTS graphics window system REQUIRED)

add_executable(saper
    main.cpp
    Game.cpp
    Cells.cpp
)

target_link_libraries(saper
    sfml-graphics
    sfml-window
    sfml-system
)
