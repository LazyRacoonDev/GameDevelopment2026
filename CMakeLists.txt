cmake_minimum_required(VERSION 3.10)
project(PlatformGame VERSION 0.1 LANGUAGES CXX)

# Set the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_GENERATOR_PLATFORM "x86")

# Include vcpkg toolchain
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_SOURCE_DIR}/vcpkg/scripts/buildsystems/vcpkg.cmake")

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Add the executable
file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(PlatformGame ${SOURCES})

# Find and link SDL3 and its components
find_package(SDL3 CONFIG REQUIRED)
target_link_libraries(PlatformGame PRIVATE $<TARGET_NAME_IF_EXISTS:SDL3::SDL3main> $<IF:$<TARGET_EXISTS:SDL3::SDL3>,SDL3::SDL3,SDL3::SDL3-static>)

find_package(SDL3_image CONFIG REQUIRED)
target_link_libraries(PlatformGame PRIVATE $<IF:$<TARGET_EXISTS:SDL3_image::SDL3_image>,SDL3_image::SDL3_image,SDL3_image::SDL3_image-static>)

find_package(SDL3_mixer CONFIG REQUIRED)
target_link_libraries(PlatformGame PRIVATE $<IF:$<TARGET_EXISTS:SDL3_mixer::SDL3_mixer>,SDL3_mixer::SDL3_mixer,SDL3_mixer::SDL3_mixer-static>)