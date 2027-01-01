cmake_minimum_required(VERSION 3.21)
project(simple_http LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(CURL REQUIRED)

add_library(simple_http INTERFACE)
add_library(SimpleHttp::simple_http ALIAS simple_http)
target_compile_features(simple_http INTERFACE cxx_std_17)
target_include_directories(simple_http INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(simple_http INTERFACE CURL::libcurl)

option(SIMPLE_HTTP_BUILD_TESTS "Build the library tests" ${PROJECT_IS_TOP_LEVEL})
option(SIMPLE_HTTP_BUILD_EXAMPLE "Build the HTTP examples" ${PROJECT_IS_TOP_LEVEL})

if(SIMPLE_HTTP_BUILD_TESTS)
  enable_testing()
  find_package(Catch2 3 CONFIG REQUIRED)
  find_package(nlohmann_json CONFIG REQUIRED)
  find_package(Python3 REQUIRED COMPONENTS Interpreter)

  add_executable(tests test/unit_tests.cpp test/integration_tests.cpp)
  target_link_libraries(tests PRIVATE simple_http Catch2::Catch2WithMain nlohmann_json::nlohmann_json)
  if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(tests PRIVATE -Wall -Werror)
  endif()
  add_test(NAME unit COMMAND tests "~[integration]")
  add_test(NAME integration COMMAND "${Python3_EXECUTABLE}"
    "${CMAKE_CURRENT_SOURCE_DIR}/test/support/server/run_tests.py"
    "$<TARGET_FILE:tests>")
endif()

if(SIMPLE_HTTP_BUILD_EXAMPLE)
  add_subdirectory(example/jsonplaceholder)
  add_executable(raw_http example/raw_http.cpp)
  target_compile_features(raw_http PRIVATE cxx_std_17)
  target_link_libraries(raw_http PRIVATE CURL::libcurl)

  if(SIMPLE_HTTP_BUILD_TESTS)
    add_test(NAME examples COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/test/support/server/run_tests.py"
      "$<TARGET_FILE:jsonplaceholder>" "$<TARGET_FILE:raw_http>")
  endif()
endif()
