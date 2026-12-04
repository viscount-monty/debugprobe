# Convenience wrapper to configure and build into build/ from the repo root.
# Usage:
#   make                                  # Build for waveshare_rp2040_zero into build/
#   make PICO_BOARD=pico                  # Build for Raspberry Pi Pico
#   make PICO_BOARD=debug_probe           # Build for Raspberry Pi Debug Probe
#   make PICO_SDK_PATH=/path/to/pico-sdk  # Use an existing Pico SDK (>= 2.3.0)
#   make PICO_TOOLCHAIN_PATH=/path/to/gcc # Use a specific arm-none-eabi-gcc toolchain
#   make clean                            # Remove build/

BUILD_DIR ?= build
PICO_BOARD ?= waveshare_rp2040_zero
CMAKE_FLAGS ?=

SDK_CMAKE_ARGS :=
ifdef PICO_SDK_PATH
SDK_CMAKE_ARGS += -DPICO_SDK_PATH="$(PICO_SDK_PATH)"
else
PICO_SDK_FETCH_FROM_GIT ?= ON
endif
ifdef PICO_SDK_FETCH_FROM_GIT
SDK_CMAKE_ARGS += -DPICO_SDK_FETCH_FROM_GIT="$(PICO_SDK_FETCH_FROM_GIT)"
endif
ifdef PICO_TOOLCHAIN_PATH
SDK_CMAKE_ARGS += -DPICO_TOOLCHAIN_PATH="$(PICO_TOOLCHAIN_PATH)"
endif

.PHONY: all configure clean

all: configure
	cmake --build "$(BUILD_DIR)" --parallel

configure:
	@if [ ! -f freertos/CMakeLists.txt ]; then \
		git submodule update --init --recursive; \
	fi
	cmake -B "$(BUILD_DIR)" -S . -DPICO_BOARD="$(PICO_BOARD)" $(SDK_CMAKE_ARGS) $(CMAKE_FLAGS)

clean:
	rm -rf "$(BUILD_DIR)"
