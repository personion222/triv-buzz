# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico2 CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(buzzer-firmware C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(buzzer-firmware buzzer-firmware.c )

pico_set_program_name(buzzer-firmware "buzzer-firmware")
pico_set_program_version(buzzer-firmware "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(buzzer-firmware 0)
pico_enable_stdio_usb(buzzer-firmware 1)

# Add the standard library to the build
target_link_libraries(buzzer-firmware
        pico_stdlib)

# Add the standard include files to the build
target_include_directories(buzzer-firmware PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

pico_add_extra_outputs(buzzer-firmware)

# led-test script
add_executable(led-test led-test.c )

pico_set_program_name(led-test "led-test")
pico_set_program_version(led-test "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(led-test 0)
pico_enable_stdio_usb(led-test 1)

# Add the standard library to the build
target_link_libraries(led-test
        pico_stdlib)

# Add the standard include files to the build
target_include_directories(led-test PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

pico_add_extra_outputs(led-test)
