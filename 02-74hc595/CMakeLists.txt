cmake_minimum_required(VERSION 3.13)

include(${CMAKE_CURRENT_LIST_DIR}/../cmake/pico_sdk_import.cmake)

project(74HC595 C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

pico_sdk_init()

add_executable(74HC595
    src/main.c
    src/shift_reg.c
)

target_include_directories(74HC595 PRIVATE include)

target_compile_options(74HC595 PRIVATE -Wall -Wextra)

target_link_libraries(74HC595 pico_stdlib)

pico_enable_stdio_usb(74HC595 1)
pico_enable_stdio_uart(74HC595 0)

pico_add_extra_outputs(74HC595)
