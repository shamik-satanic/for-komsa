cmake_minimum_required(VERSION 3.30)
project(hospital)

set(CMAKE_CXX_STANDARD 20)

add_executable(hospital main.cpp
        patient.cpp
        patient.h
        doctor.cpp
        doctor.h
        room.cpp
        room.h
        logger.cpp
        logger.h
        simulation.cpp
        simulation.h)
