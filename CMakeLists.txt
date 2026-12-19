cmake_minimum_required(VERSION 3.20)

project(Sconker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib CONFIG REQUIRED)

add_executable(Sconker
        src/main.cpp
)

target_include_directories(Sconker PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# Link raylib
target_link_libraries(Sconker PRIVATE raylib)

# Copy assets next to executable
add_custom_command(TARGET Sconker POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:Sconker>/assets"
)
