cmake_minimum_required(VERSION 3.13..3.27)

# initialize the SDK directly
include(pico_sdk_import.cmake)

project(alarm)

# initialize the Raspberry Pi Pico SDK
pico_sdk_init()

add_executable(alarm
    src/alarm.c
    src/timer.c
    src/input.c
)

target_compile_options(alarm PRIVATE -Wall -Wextra -Werror -Os)

# Add pico_stdlib library which aggregates commonly used features
target_link_libraries(alarm pico_stdlib pico_cyw43_arch_none)

target_include_directories(alarm PRIVATE
	$(CMAKE_CURRENT_LIST)/src)

pico_add_extra_outputs(alarm)
pico_enable_stdio_usb(alarm 1)
pico_enable_stdio_uart(alarm 0)
