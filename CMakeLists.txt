cmake_minimum_required(VERSION 3.20)
project("Sq" LANGUAGES C)

# Add each new implementation file here.
add_executable(app src/main.c src/stack.c src/queue.c
        include/parkinglot.h
        src/parkinglot.cpp)
target_include_directories(app PRIVATE include)
set_target_properties(app PROPERTIES
    C_STANDARD 17
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIG>"
)

