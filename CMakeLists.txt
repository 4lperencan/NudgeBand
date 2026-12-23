cmake_minimum_required(VERSION 4.4)
project(Start_Semester_Final_Project)

set(CMAKE_CXX_STANDARD 14)

add_executable(Start_Semester_Final_Project
        code/alarm-detector/sound.cpp
        code/alarm-detector/detector.cpp
        code/alarm-detector/fft.cpp)
