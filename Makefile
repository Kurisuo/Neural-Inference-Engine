# Build from repo root:
#   mingw32-make test
#   mingw32-make test_validation
#   mingw32-make bench
#
# Engine .cpp units: Matrix, Layer, Network
# Header-only: activations.h, WeightLoader.h (do not compile as TUs)
#
# TWO CONFIGURATIONS, ON PURPOSE:
#   tests  (CXXFLAGS)  -O2, asserts ON  — correctness must stay checkable
#   bench  (RELFLAGS)  -O2 + -DNDEBUG   — asserts OFF for honest throughput
# -DNDEBUG matters: Matrix::at() runs two assert comparisons per element
# access, three accesses per multiply-accumulate, ~109k MACs per image. It must
# not be in the numbers you quote. It must ALSO never be set for the tests,
# because assert() compiled out means test_validation passes vacuously.

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -I src
RELFLAGS ?= -std=c++17 -O2 -DNDEBUG -Wall -Wextra -I src

# -static: WinLibs/MinGW DLLs often aren't on PATH when make runs the binary.
# It does not link on macOS (no static crt0), so keep it Windows-only.
ifeq ($(OS),Windows_NT)
  LDFLAGS ?= -static
else
  LDFLAGS ?=
endif

BUILD_DIR := build
REL_DIR   := build/release

MATRIX_OBJ  := $(BUILD_DIR)/Matrix.o
LAYER_OBJ   := $(BUILD_DIR)/Layer.o
NETWORK_OBJ := $(BUILD_DIR)/Network.o
ENGINE_OBJS := $(MATRIX_OBJ) $(LAYER_OBJ) $(NETWORK_OBJ)

REL_ENGINE_OBJS := $(REL_DIR)/Matrix.o $(REL_DIR)/Layer.o $(REL_DIR)/Network.o

ifeq ($(OS),Windows_NT)
  MKDIR_CMD     = if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
  MKDIR_REL_CMD = if not exist $(subst /,\,$(REL_DIR)) mkdir $(subst /,\,$(REL_DIR))
  RMDIR_CMD     = if exist $(BUILD_DIR) rmdir /S /Q $(BUILD_DIR)
else
  MKDIR_CMD     = mkdir -p $(BUILD_DIR)
  MKDIR_REL_CMD = mkdir -p $(REL_DIR)
  RMDIR_CMD     = rm -rf $(BUILD_DIR)
endif

# --- formatting (clang-format, style from .clang-format) ---
# Falls back to the copy bundled with the VS Code / Cursor C++ extension when
# clang-format is not on PATH. Override with: make format CLANG_FORMAT=/path/to/it
HOME_DIR      := $(subst \,/,$(USERPROFILE))
CF_CANDIDATES := $(wildcard $(HOME_DIR)/.cursor/extensions/ms-vscode.cpptools-*/LLVM/bin/clang-format.exe) \
                 $(wildcard $(HOME_DIR)/.vscode/extensions/ms-vscode.cpptools-*/LLVM/bin/clang-format.exe)
CLANG_FORMAT  ?= $(firstword $(CF_CANDIDATES) clang-format)

FORMAT_FILES := $(wildcard src/*.cpp) $(wildcard src/*.h) $(wildcard tests/*.cpp)

.PHONY: all bench test test_matrix test_activations test_network test_validation clean format format-check compile_commands

all: test_validation

$(BUILD_DIR):
	$(MKDIR_CMD)

$(REL_DIR):
	$(MKDIR_REL_CMD)

$(MATRIX_OBJ): src/Matrix.cpp src/matrix.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c src/Matrix.cpp -o $@

$(LAYER_OBJ): src/Layer.cpp src/layer.h src/matrix.h src/activations.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c src/Layer.cpp -o $@

$(NETWORK_OBJ): src/Network.cpp src/network.h src/layer.h src/matrix.h src/activations.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c src/Network.cpp -o $@

# --- release objects: same sources, asserts compiled out (bench only) ---
$(REL_DIR)/Matrix.o: src/Matrix.cpp src/matrix.h | $(REL_DIR)
	$(CXX) $(RELFLAGS) -c src/Matrix.cpp -o $@

$(REL_DIR)/Layer.o: src/Layer.cpp src/layer.h src/matrix.h src/activations.h | $(REL_DIR)
	$(CXX) $(RELFLAGS) -c src/Layer.cpp -o $@

$(REL_DIR)/Network.o: src/Network.cpp src/network.h src/layer.h src/matrix.h src/activations.h | $(REL_DIR)
	$(CXX) $(RELFLAGS) -c src/Network.cpp -o $@

# Phase 4 benchmark. Run from the repo root so data/ paths resolve.
# Reports throughput AND agreement — see the study bank in src/main.cpp.
bench: $(REL_ENGINE_OBJS) src/main.cpp src/weightloader.h | $(REL_DIR)
	$(CXX) $(RELFLAGS) src/main.cpp $(REL_ENGINE_OBJS) -o $(BUILD_DIR)/bench $(LDFLAGS)
	$(BUILD_DIR)/bench

test_matrix: $(MATRIX_OBJ) tests/test_matrix.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/test_matrix.cpp $(MATRIX_OBJ) -o $(BUILD_DIR)/test_matrix $(LDFLAGS)
	$(BUILD_DIR)/test_matrix

test_activations: $(MATRIX_OBJ) tests/test_activations.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/test_activations.cpp $(MATRIX_OBJ) -o $(BUILD_DIR)/test_activations $(LDFLAGS)
	$(BUILD_DIR)/test_activations

test_network: $(ENGINE_OBJS) tests/test_network.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/test_network.cpp $(ENGINE_OBJS) -o $(BUILD_DIR)/test_network $(LDFLAGS)
	$(BUILD_DIR)/test_network

test_validation: $(ENGINE_OBJS) tests/test_validation.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/test_validation.cpp $(ENGINE_OBJS) -o $(BUILD_DIR)/test_validation $(LDFLAGS)
	$(BUILD_DIR)/test_validation

test: test_matrix test_activations test_network

clean:
	$(RMDIR_CMD)

# IntelliSense / clangd database (regenerate on each machine — paths are absolute).
compile_commands:
	@python3 -c 'import json,os; r=os.path.abspath("."); \
units=["src/Matrix.cpp","src/Layer.cpp","src/Network.cpp","src/main.cpp","tests/test_matrix.cpp","tests/test_activations.cpp","tests/test_network.cpp","tests/test_validation.cpp"]; \
open("compile_commands.json","w").write(json.dumps([{"directory":r,"file":u,"arguments":["$(CXX)","-std=c++17","-Wall","-Wextra","-Isrc","-c",u]} for u in units], indent=2)); \
print("wrote compile_commands.json")'

# Rewrite files in place.
format:
	"$(CLANG_FORMAT)" -i --style=file $(FORMAT_FILES)

# Report files that need formatting; nonzero exit if any do. Changes nothing.
format-check:
	"$(CLANG_FORMAT)" --dry-run --Werror --style=file $(FORMAT_FILES)
