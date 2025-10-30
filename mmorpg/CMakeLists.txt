cmake_minimum_required(VERSION 3.30)
project(mmorpg)

set(CMAKE_CXX_STANDARD 20)

add_executable(mmorpg main.cpp
        character.cpp
        character.h
        equipment.cpp
        equipment.h
        weapon.cpp
        weapon.h
        accessory.cpp
        accessory.h)
