cmake_minimum_required(VERSION 3.13)
project(PantryLights)

# --- PlatformIO Project Configuration ---
# To get full code completion and IDE integration, run:
# pio init --ide clion
# inside this directory from your terminal.

# Define PlatformIO targets for CLion
add_custom_target(
    PlatformIO_Build ALL
    COMMAND platformio run
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Building PlatformIO Project"
)

add_custom_target(
    PlatformIO_Upload
    COMMAND platformio run --target upload
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Uploading PlatformIO Project"
)

add_custom_target(
    PlatformIO_Clean
    COMMAND platformio run --target clean
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Cleaning PlatformIO Project"
)

add_custom_target(
    PlatformIO_Monitor
    COMMAND platformio device monitor
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "PlatformIO Monitor"
)

# Dummy target to make CLion index the source files
# We exclude it from ALL so it doesn't try to build with the host compiler
add_executable(PantryLights_Sources EXCLUDE_FROM_ALL main.cpp)
