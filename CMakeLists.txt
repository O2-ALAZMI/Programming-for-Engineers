cmake_minimum_required(VERSION 3.10)
project(power_quality_analyser C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(analyser
    main.c
    waveform.c
    io.c
)

target_link_libraries(analyser m)
