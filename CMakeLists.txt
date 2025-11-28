cmake_minimum_required(VERSION 3.10)
project(MyProject)

# Set the C standard
set(CMAKE_C_STANDARD 11)

# Include directories
include_directories(include)

# Add subdirectories for task and scheduler
add_subdirectory(task)
add_subdirectory(scheduling)

# Add the main executable
add_executable(main main.c)

# Link the task and scheduler libraries
target_link_libraries(main task scheduler)
