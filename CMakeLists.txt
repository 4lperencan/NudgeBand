cmake_minimum_required(VERSION 4.4)
project(Start_Semester_Final_Project)

set(CMAKE_CXX_STANDARD 14)

add_executable(Start_Semester_Final_Project
        code/alarm-detector/sound.cpp
        code/alarm-detector/detector.cpp
        code/alarm-detector/fft.cpp
        code/alarm-detector/wav.cpp)

add_executable(doorbell_test
        code/alarm-detector/doorbell_test.cpp
        code/alarm-detector/doorbell.cpp
        code/alarm-detector/fft.cpp
        code/alarm-detector/wav.cpp)

add_executable(wristband_test
        code/alarm-detector/wristband_test.cpp
        code/alarm-detector/wristband.cpp
        code/alarm-detector/detector.cpp
        code/alarm-detector/doorbell.cpp
        code/alarm-detector/fft.cpp
        code/alarm-detector/wav.cpp)
