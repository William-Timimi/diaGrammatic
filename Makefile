# Convenience wrapper around the CMake build (CMake + Ninja + the Qt 6 MinGW kit).
# This reproduces exactly how the project is built and tested during development.
#
# Usage (Windows, using the MinGW kit's make at
# C:\Qt\Tools\mingw1310_64\bin\mingw32-make.exe):
#
#   mingw32-make            # configure + build the app and tests
#   mingw32-make run        # build, bundle Qt DLLs, then launch the app
#   mingw32-make test       # build + run the unit tests via ctest
#   mingw32-make deploy     # bundle the Qt runtime next to the executables
#   mingw32-make icons      # fetch the Lucide icon library if missing
#   mingw32-make clean      # delete the build directory
#
# The first build also fetches the Lucide icon library (it is not checked in)
# via scripts/fetch_icons.cmake. It uses only CMake built-ins, so no extra
# tooling is required beyond CMake.
#
# Override toolchain locations on the command line if yours differ, e.g.:
#   mingw32-make QT_PREFIX=C:/Qt/6.8.0/mingw_64

QT_PREFIX    ?= C:/Qt/6.11.1/mingw_64
CXX_COMPILER ?= C:/Qt/Tools/mingw1310_64/bin/g++.exe
BUILD_DIR    ?= build_app
WINDEPLOYQT  ?= $(QT_PREFIX)/bin/windeployqt.exe

APP   := $(BUILD_DIR)/uml_prompt_generator.exe
TESTS := $(BUILD_DIR)/uml_tests.exe

# The Lucide icon library is fetched on demand rather than checked in (see
# scripts/fetch_icons.cmake and .gitignore). resources.qrc compiles some of
# those icons into the binary, so the library must exist before we
# configure/build. The script touches this stamp on success; Make treats the
# stamp as a file target, so the recipe runs only when the stamp is missing.
ICON_STAMP := .lucide.stamp

.PHONY: all configure build deploy run test clean icons

all: build

# Ensure the icon library is present. Depends on the stamp file: if the stamp
# is missing, Make runs the fetch script (which downloads the icons and creates
# the stamp); if it already exists, this is a no-op.
icons: $(ICON_STAMP)

$(ICON_STAMP):
	cmake -P scripts/fetch_icons.cmake

configure: $(ICON_STAMP)
	cmake -S . -B $(BUILD_DIR) -G Ninja -DCMAKE_PREFIX_PATH="$(QT_PREFIX)" -DCMAKE_CXX_COMPILER="$(CXX_COMPILER)"

build: configure
	cmake --build $(BUILD_DIR)

# windeployqt copies the required Qt DLLs + platform plugins next to an exe so it
# runs without Qt on PATH.
deploy: build
	"$(WINDEPLOYQT)" "$(APP)" --no-translations
	"$(WINDEPLOYQT)" "$(TESTS)" --no-translations

run: deploy
	"$(APP)"

# Deploy the test exe first so the bundled platform plugin is present, then run
# the suite. (Do NOT set QT_QPA_PLATFORM=offscreen here: windeployqt does not
# bundle the offscreen plugin. For headless/offscreen runs put $(QT_PREFIX)/bin
# on PATH instead -- see README.)
test: build
	"$(WINDEPLOYQT)" "$(TESTS)" --no-translations
	ctest --test-dir $(BUILD_DIR) --output-on-failure

clean:
	cmake -E rm -rf $(BUILD_DIR)
