cmake_minimum_required(VERSION 3.10)
project(R6S_ESP)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add source files
set(SOURCES
    src/Main.cpp
    src/ESP.cpp
)

set(HEADERS
    src/ESP.h
    src/Vector3.h
    src/Memory.h
)

# Create DLL
add_library(R6S_ESP SHARED ${SOURCES} ${HEADERS})

# Link Windows libraries
target_link_libraries(R6S_ESP 
    kernel32
    user32
    d3d9
    d3dx9
)

# Set output directory
set_target_properties(R6S_ESP PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
