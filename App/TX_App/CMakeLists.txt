cmake_minimum_required(VERSION 3.13)

set(TX_TARGET_NAME "can-tx-app")

add_compile_definitions(APP_NAME="${TX_TARGET_NAME}")
add_compile_definitions(APP_VERSION="${APP_VERSION_NUMBER}")
add_compile_definitions(BUILD_NUM=${BUILD_NUMBER})

# Add entrypoint for the App 
add_executable( 
    ${TX_TARGET_NAME}    
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.c 
)

# Set program metadata
pico_set_program_name(${TX_TARGET_NAME} "${PROJECT_NAME}")
pico_set_program_version(${TX_TARGET_NAME} "${PROJECT_VERSION}")

# Set app-specific output directory
set_target_properties(${TX_TARGET_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/output"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/output"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/output"
)

target_include_directories(${TX_TARGET_NAME}  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/conf
)

# Add App specific libraries
target_link_libraries(
    ${TX_TARGET_NAME} LINK_PUBLIC
    common  
    pico_stdlib
    freertos_kernel
    hardware_spi
    hardware_dma
    canopen-stack
)

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(${TX_TARGET_NAME}  0)
pico_enable_stdio_usb(${TX_TARGET_NAME}  1)

pico_add_extra_outputs(${TX_TARGET_NAME})
