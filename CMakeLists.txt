cmake_minimum_required(VERSION 3.30)
project(8bit-cpu-simulated C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include)

set(SOURCES
    main.c
    src/ALU.c
    src/memory.c
    src/registers.c
    src/get_program.c
    src/control_unit.c
)

add_executable(8bit-cpu-simulated ${SOURCES})
