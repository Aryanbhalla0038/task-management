cmake_minimum_required(VERSION 3.10)
project(TaskManagementSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SQLite3
find_package(SQLite3 REQUIRED)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/Database.cpp
    src/main.cpp
)

# Create executable
add_executable(task_manager ${SOURCES})

# Link SQLite3
target_link_libraries(task_manager PRIVATE SQLite3::SQLite3)

# Output directory
set_target_properties(task_manager PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/build"
)

# Installation
install(TARGETS task_manager DESTINATION bin)
