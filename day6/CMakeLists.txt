cmake_minimum_required(VERSION 4.5)

project(aoc2026)

# Create a sources variable with a link to all cpp files to compile
set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
)

# Add an executable with the above sources
add_executable(day6 ${SOURCES})

# Set the directories that should be included in the build command for this target
# when running g++ these will be included as -I/directory/path/
target_include_directories(day6
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)