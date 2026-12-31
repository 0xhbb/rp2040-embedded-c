cmake_minimum_required(VERSION 3.13)

include(${CMAKE_CURRENT_LIST_DIR}/../cmake/pico_sdk_import.cmake)

project(gpio_btn_led C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

pico_sdk_init()

add_executable(gpio_btn_led src/main.c)

target_compile_options(gpio_btn_led PRIVATE -Wall -Wextra)

target_link_libraries(gpio_btn_led pico_stdlib)

pico_enable_stdio_usb(gpio_btn_led 1)
pico_enable_stdio_uart(gpio_btn_led 0)

pico_add_extra_outputs(gpio_btn_led)
