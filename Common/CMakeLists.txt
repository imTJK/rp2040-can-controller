add_library(
    common STATIC
    src/mcp25625.c
)

target_include_directories(
    common PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/conf
)

target_link_libraries(
    common PUBLIC
    pico_stdlib
    hardware_spi
    hardware_dma
    freertos_kernel
)