cmake_minimum_required(VERSION 4.3)
project(ASCIIRPG)

set(CMAKE_CXX_STANDARD 20)

add_executable(ASCIIRPG main.cpp
        Art.cpp
        Art.h
        Entity.h
        LinkedList.h
        Queue.h
        Enemies.h
        AttackGraph.h
        Leaderboard.h
)

if(MINGW)
    target_link_options(ASCIIRPG PRIVATE -static-libgcc -static-libstdc++)
endif()

configure_file(art.txt art.txt COPYONLY)

if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/leaderboard.txt")
    configure_file(leaderboard.txt leaderboard.txt COPYONLY)
endif()