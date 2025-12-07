cmake_minimum_required(VERSION 3.10)
project(MyProject)

# Set the C standard
set(CMAKE_C_STANDARD 11)


# Add subdirectories for task and scheduler
add_subdirectory(task)
add_subdirectory(scheduling)

# Add the main executable
add_executable(scheduling_sim main.c)

# Link the task and scheduler libraries
target_link_libraries(scheduling_sim task_lib scheduler_lib)

target_include_directories(scheduling_sim PRIVATE ${PROJECT_SOURCE_DIR}/includes)