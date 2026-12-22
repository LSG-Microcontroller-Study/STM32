cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME FreeRTOS_Queue)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# External UART Ring Buffer library (same repository used by the UART example).
# The default assumes both LSG repositories are cloned under the same root.
set(UART_RING_BUFFER_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../../LSG-Microcontroller-Libraries/STM32/UART Ring Buffer"
    CACHE PATH "Percorso della libreria UART Ring Buffer")

if(NOT EXISTS "${UART_RING_BUFFER_DIR}/Src/UartRingbuffer.c" OR
   NOT EXISTS "${UART_RING_BUFFER_DIR}/Inc/UartRingbuffer.h")
    message(FATAL_ERROR
        "UART Ring Buffer not found at: ${UART_RING_BUFFER_DIR}. "
        "Set UART_RING_BUFFER_DIR to the local library folder.")
endif()

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    "${UART_RING_BUFFER_DIR}/Src/UartRingbuffer.c"
    # Add user sources here
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    "${UART_RING_BUFFER_DIR}/Inc"
    # Add user defined include paths
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)
