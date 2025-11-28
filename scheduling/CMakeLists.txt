# Create a library for the scheduler implementation
add_library(scheduler
    scheduler.c
    scheduling-algorithms.c
)

# Set the include directory for this library
target_include_directories(scheduler PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

# Link the task library to the scheduler library
target_link_libraries(scheduler task)
