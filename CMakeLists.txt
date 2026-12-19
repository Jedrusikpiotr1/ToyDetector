cmake_minimum_required(VERSION 3.16)
project(ToyDetector VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(TD_BUILD_TESTS "Build unit tests" ON)

# --- biblioteka ---
add_library(toydetector
  src/version.cpp
  src/detector.cpp
  src/generator.cpp)
target_include_directories(toydetector PUBLIC include)
target_compile_options(toydetector PRIVATE -Wall -Wextra -Wpedantic)

# --- aplikacja ---
add_executable(toydetector_app src/main.cpp)
target_link_libraries(toydetector_app PRIVATE toydetector)

# --- testy ---
if(TD_BUILD_TESTS)
  include(FetchContent)
  FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2)
  FetchContent_MakeAvailable(Catch2)

  enable_testing()
  add_executable(td_tests
    tests/test_version.cpp
    tests/test_vec3.cpp
    tests/test_particle.cpp
    tests/test_detector.cpp
    tests/test_generator.cpp)
  target_link_libraries(td_tests PRIVATE toydetector Catch2::Catch2WithMain)

  include(CTest)
  include(Catch)
  catch_discover_tests(td_tests)
endif()
