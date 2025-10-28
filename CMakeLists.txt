cmake_minimum_required(VERSION 3.15)
project(winmidi-c C)

# Optional: enforce C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME} src/main.c)

# Link the WinMM library (part of the Windows SDK)
target_link_libraries(${PROJECT_NAME} PRIVATE winmm)