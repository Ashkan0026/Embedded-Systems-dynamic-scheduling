# Create a library for the task implementation
add_library(task_lib
    task.c
)

# Set the include directory for this library
target_include_directories(task_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../includes)