cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(pico2_final_firmware C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

pico_sdk_init()

include(FreeRTOS_Kernel_import.cmake)

add_executable(pico2_final_firmware
        src/main.c
)

target_include_directories(pico2_final_firmware PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(pico2_final_firmware PRIVATE
        pico_stdlib
        FreeRTOS-Kernel-Heap4
)

pico_enable_stdio_usb(pico2_final_firmware 1)
pico_enable_stdio_uart(pico2_final_firmware 0)

pico_add_extra_outputs(pico2_final_firmware)

target_compile_definitions(pico2_final_firmware PRIVATE
        configNUMBER_OF_CORES=1
)