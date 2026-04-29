cmake_minimum_required(VERSION 3.10)
project(ThreadingEngine C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(inc utils)

set(SOURCES
    src/thread.c
    src/scheduler.c
    src/arch/switch.s
    utils/queue.c
    testing/main.c
)

add_executable(threading_engine ${SOURCES})

target_include_directories(threading_engine PRIVATE inc utils)