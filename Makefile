BUILD_DIR ?= build

.PHONY: all build tests check unit_tests integration_tests clean
all: check

build:
	cmake -S . -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR) --parallel

tests: build

check: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure

unit_tests: build
	ctest --test-dir $(BUILD_DIR) -R '^unit$' --output-on-failure

integration_tests: build
	ctest --test-dir $(BUILD_DIR) -R '^integration$' --output-on-failure

clean:
	@if [ -f "$(BUILD_DIR)/CMakeCache.txt" ]; then cmake --build "$(BUILD_DIR)" --target clean; fi
