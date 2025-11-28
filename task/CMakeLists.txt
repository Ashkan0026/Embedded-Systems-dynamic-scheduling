# Create a library for the task implementation
add_library(task
    task.c
)

# Set the include directory for this library
target_include_directories(task PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)