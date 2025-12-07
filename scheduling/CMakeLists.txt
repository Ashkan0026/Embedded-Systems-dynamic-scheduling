# Create a library for the scheduler implementation
add_library(scheduler_lib
    scheduler.c
    scheduling-algorithms.c
)

# Set the include directory for this library
target_include_directories(scheduler_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../includes)

# Link the task library to the scheduler library
target_link_libraries(scheduler_lib task_lib)
