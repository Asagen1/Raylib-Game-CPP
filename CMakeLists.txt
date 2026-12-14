cmake_minimum_required(VERSION 3.20)
project(iron_tide LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

set(RAYLIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/raylib")
if(NOT EXISTS "${RAYLIB_DIR}/lib/libraylib.a")
  message(FATAL_ERROR "raylib not found in vendor/raylib. Run tools/fetch_raylib.ps1")
endif()

file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(game ${SOURCES})
target_include_directories(game PRIVATE "${RAYLIB_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_directories(game PRIVATE "${RAYLIB_DIR}/lib")
target_link_libraries(game PRIVATE raylib opengl32 gdi32 winmm)
target_compile_options(game PRIVATE -Wall -Wextra -Wno-unused-parameter)
