# Generated Cmake Pico project file
cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Project data
set(PROJECT_NAME "rp2040-can-controller")
set(BUILD_NUMBER "1")

# Extendable App format
set(APP_NAME              "rp2040-can-controller-test")
set(APP_VERSION_NUMBER    "0.1.0")
set(TX_APP_DIRECTORY "${CMAKE_SOURCE_DIR}/App/TX_App")
set(RX_APP_DIRECTORY "${CMAKE_SOURCE_DIR}/App/RX_App")

# Set directory for common source code
set(COMMON_CODE_DIRECTORY "${CMAKE_SOURCE_DIR}/Common")

# CMAKE data
set(CMAKE_IMPORT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/cmake")

# CANOpen data
set(CO_TARGET   "canopen-stack")
set(CO_PROJECT  "embedded-office/canopen-stack")
set(CO_VERSION  "4.4.0")

# FreeRTOS data
set(FREERTOS_PORT                           GCC_ARM_CM0 CACHE STRING "")
set(FREERTOS_TARGET                         "FreeRTOS-Kernel")
set(FREERTOS_PROJECT                        "FreeRTOS/FreeRTOS-Kernel")
set(FREERTOS_VERSION                        "11.2.0")
set(FREERTOS_CFG_DIRECTORY                  "${COMMON_CODE_DIRECTORY}/conf")

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD adafruit_feather_rp2040 CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
file(
    DOWNLOAD
    https://raw.githubusercontent.com/raspberrypi/pico-sdk/refs/heads/master/external/pico_sdk_import.cmake
    ${CMAKE_IMPORT_DIRECTORY}/pico_sdk_import.cmake
)

include(${CMAKE_IMPORT_DIRECTORY}/pico_sdk_import.cmake)

# Pull in CMAKE Package Manager
file(
   DOWNLOAD
   https://github.com/cpm-cmake/CPM.cmake/releases/download/v0.38.3/CPM.cmake
   ${CMAKE_IMPORT_DIRECTORY}/CPM.cmake
   EXPECTED_HASH SHA256=cc155ce02e7945e7b8967ddfaff0b050e958a723ef7aad3766d368940cb15494
)
include(${CMAKE_IMPORT_DIRECTORY}/CPM.cmake)

# Set project details
project(
    ${PROJECT_NAME} 
    LANGUAGES   C CXX ASM
    DESCRIPTION "Simple CAN Test utilizing FreeRTOS"
)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# FreeRTOS configuration
add_library(freertos_config INTERFACE)
target_include_directories(freertos_config SYSTEM INTERFACE ${FREERTOS_CFG_DIRECTORY})
target_compile_definitions(freertos_config INTERFACE projCOVERAGE_TEST=0)

# Add Packages (FreeRTOS & CANOpen)
CPMAddPackage(
    NAME ${FREERTOS_TARGET}
    URL https://github.com/${FREERTOS_PROJECT}/releases/download/V${FREERTOS_VERSION}/${FREERTOS_TARGET}V${FREERTOS_VERSION}.zip
    VERSION ${FREERTOS_VERSION}
)

CPMAddPackage(
  NAME    ${CO_TARGET}
  URL     https://github.com/${CO_PROJECT}/releases/download/v${CO_VERSION}/${CO_TARGET}-src.zip
  VERSION ${CO_VERSION}
)

# Link FreeRTOSConfig.h
target_link_libraries(freertos_kernel
    INTERFACE
        freertos_config
)

add_subdirectory(${COMMON_CODE_DIRECTORY})
add_subdirectory(${TX_APP_DIRECTORY})
add_subdirectory(${RX_APP_DIRECTORY})