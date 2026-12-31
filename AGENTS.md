# simple_http agent guidelines

## Project context

Simple Http is a header-only C++ wrapper for libcurl that aims for type safety and
ergonomics with a small footprint.

- `simple_http.hpp`: the whole library, in namespace `SimpleHttp`
- `test/unit_tests.cpp`, `test/integration_tests.cpp`: Catch2 tests
  (`test/catch.hpp` and `test/json.hpp` are included headers)
- `test/support/server/`: Flask server (`server.py`, `requirements.txt`) for
  local testing
- `example/jsonplaceholder/`: CMake example that consumes the library

## Build and checks

Building needs `g++` with C++17 and libcurl.

- `make` (or `make all`): build the `tests` binary from both test files and run it
- `make tests`: build the `tests` binary without running it. To run only the unit
  tests, without the test server, follow with `./tests '~Integration Tests'`
  (standard Catch2 test exclusion; not run here)
- `make unit_tests`: does not link on its own, because `test/unit_tests.cpp` has
  no `main` (`CATCH_CONFIG_MAIN` is only in `test/integration_tests.cpp`)
- `make integration_tests`: build the integration test binary; run it with
  `./integration_tests`
- `make clean`: remove `test/*.o` and `tests`

For the test server, install `test/support/server/requirements.txt` and run
`python test/support/server/server.py`.

## Pitfalls

- `make` runs the integration tests too, which use `localhost:5000`: start the
  test server first.
- The Makefile compiles with `-std=c++17` and `-Werror`, while `.clangd` sets
  `-std=c++20`; code must build as C++17.
- The example fetches `simple_http` from GitHub `master`, so building it does not
  test your local `simple_http.hpp`.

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
