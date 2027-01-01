# simple_http agent guidelines

## Project context

Simple Http is a header-only C++17 wrapper for libcurl that aims for type
safety and ergonomics with a small footprint.

- `simple_http.hpp`: the library, in namespace `SimpleHttp`.
- `test/unit_tests.cpp`, `test/integration_tests.cpp`: Catch2 v3 tests.
- `test/support/server/`: Flask loopback fixture and test runner.
- `example/`: raw libcurl and typed JSONPlaceholder examples.
- `CMakeLists.txt`: library target, tests, and examples.
- `Dockerfile`: Ubuntu toolchain for local and CI validation.

## Build and checks

Requires a C++17 compiler, CMake 3.21 or newer, and libcurl. Tests and examples
use Catch2 v3, nlohmann/json, and a Python interpreter with Flask installed.
The README documents the packages and Docker build.

- `cmake -S . -B build`
- `cmake --build build --parallel`
- `ctest --test-dir build --output-on-failure`
- `make`: configure, build, and run all CTest checks.
- `make tests`: configure and build without running the checks.
- `make unit_tests`, `make integration_tests`: run the corresponding checks.
- `make clean`: clean configured build outputs.

The CTest fixture automatically starts a loopback server on a free port.
CI runs the same commands in the Docker toolchain.

## Pitfalls

- Keep the library compatible with C++17.
- The library is header-only. The `SimpleHttp::simple_http` target supplies
  include paths and libcurl linkage.
- Preserve `HttpResult` and `HttpFailure` distinctions. A completed transfer
  may produce an HTTP response that fails the caller's success predicate.
- JSON parsing belongs to consuming application code.
- Integration tests must not rely on the public JSONPlaceholder API. They
  exercise deterministic local endpoints using the actual library and examples.
- The repository intentionally uses packaged Catch2 and nlohmann/json
  dependencies rather than vendored obsolete single-header copies.

## Maintaining agent instructions

This file is the shared repository guidance. Keep tool-specific instruction
files focused on loading or referring to these guidelines so that assistants
receive consistent instructions.

The full set of AI rules files is:

- `AGENTS.md`
- `CLAUDE.md`
- `GEMINI.md`
- `.github/copilot-instructions.md`
- `.amazonq/rules/project.md`
- `.aider.conf.yml`

Whenever asked to add or update AI rules files, cover the full set.
