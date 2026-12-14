cmake_minimum_required(VERSION 4.3)
project(ASCIIRPG)

set(CMAKE_CXX_STANDARD 20)

add_executable(ASCIIRPG main.cpp
        Art.cpp
        Art.h
        Entity.h
        LinkedList.h
)
