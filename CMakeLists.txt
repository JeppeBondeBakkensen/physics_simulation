cmake_minimum_required(VERSION 3.24)

project(
  physics
  VERSION 0.1.0
  LANGUAGES CXX
)

add_executable(physics src/main.cpp)

target_compile_features(physics PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(physics PRIVATE /W4)
else()
  target_compile_options(physics PRIVATE -Wall -Wextra -Wpedantic)
endif()

find_package(raylib CONFIG QUIET)

if(raylib_FOUND)
  target_link_libraries(physics PRIVATE raylib)
else()
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(RAYLIB REQUIRED IMPORTED_TARGET raylib)
  target_link_libraries(physics PRIVATE PkgConfig::RAYLIB)
endif()
