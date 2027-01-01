# Simple Http

Simple Http is a header-only C++17 wrapper for libcurl. It introduces type safety and ergonomics while maintaining a small footprint. The library represents the outcome of an HTTP request as an `HttpResult`, which holds either an `HttpFailure` or an `HttpSuccess`. Failures contain either a libcurl error or the HTTP response that failed the application's status predicate.

## Quick Start

See [the JSONPlaceholder example](example/jsonplaceholder/main.cpp) and the associated [article](https://aaronbedra.com/post/failure_synthesis/). The example matches all of the HTTP result paths and parses the JSON response into an application-specific result. By default, the client expects an HTTP 200 response. Callers can pass their own predicate, for example `SimpleHttp::successful()` for any 2xx response.

## Build and test

On Ubuntu, install the C++ toolchain and the test and example dependencies.

```sh
sudo apt update
sudo apt install build-essential cmake libcurl4-openssl-dev catch2 nlohmann-json3-dev python3 python3-flask
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Alternatively, install Flask in a virtual environment using `test/support/server/requirements.txt` and configure CMake with the environment's Python interpreter. CTest starts an isolated loopback server on an available port and runs both integration and example tests. An Internet connection is unnecessary for the tests.

The Makefile provides convenience targets for these same CMake commands. `make` builds and tests the project, and `make tests` builds without running the tests.

Run the examples from the build directory:

```sh
./build/raw_http
./build/example/jsonplaceholder/jsonplaceholder
```

Both commands accept an optional URL argument for testing another endpoint.

## Docker

The provided Dockerfile installs the build and test dependencies.

```sh
docker build -t simple-http .
docker run --rm --user "$(id -u):$(id -g)" \
  --volume "$PWD:/work" --workdir /work simple-http \
  bash -ec 'cmake -S . -B build; cmake --build build --parallel 2; ctest --test-dir build --output-on-failure'
```

GitHub Actions runs these checks on commits and pull requests.

## Installation

The library consists of `simple_http.hpp` and requires libcurl. You can add the header to an existing C++17 project and link libcurl directly, or consume the CMake target through `FetchContent`:

```cmake
include(FetchContent)

FetchContent_Declare(simple_http
    GIT_REPOSITORY https://github.com/abedra/simple_http
    GIT_TAG master # Pin an exact commit or release in your own project.
)
FetchContent_MakeAvailable(simple_http)

target_link_libraries(${PROJECT_NAME} PRIVATE SimpleHttp::simple_http)
```

The target provides its include directory, C++17 requirement, and libcurl linkage. Test and example dependencies are needed only when their respective build options are enabled.

## Advanced Usage

The [unit tests](test/unit_tests.cpp) and [integration tests](test/integration_tests.cpp) are a good source of examples for the features provided by Simple Http.
