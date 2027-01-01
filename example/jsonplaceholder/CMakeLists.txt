cmake_minimum_required(VERSION 3.21)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  project(jsonplaceholder LANGUAGES CXX)
  add_subdirectory(../.. simple_http EXCLUDE_FROM_ALL)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(nlohmann_json CONFIG REQUIRED)
add_executable(jsonplaceholder main.cpp)
target_link_libraries(jsonplaceholder PRIVATE SimpleHttp::simple_http nlohmann_json::nlohmann_json)
