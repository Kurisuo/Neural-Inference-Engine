# Build from repo root:
#   mingw32-make test_matrix
#   mingw32-make test
#   mingw32-make demo
#
# Engine .cpp units: Matrix, Layer, Network
# Header-only: activations.h, WeightLoader.h (do not compile as TUs)

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -I src
# -static: WinLibs/MinGW DLLs often aren't on PATH when make runs the binary
LDFLAGS  ?= -static

BUILD_DIR := build

MATRIX_OBJ  := $(BUILD_DIR)/Matrix.o
LAYER_OBJ   := $(BUILD_DIR)/Layer.o
NETWORK_OBJ := $(BUILD_DIR)/Network.o
ENGINE_OBJS := $(MATRIX_OBJ) $(LAYER_OBJ) $(NETWORK_OBJ)

ifeq ($(OS),Windows_NT)
  MKDIR_CMD = if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
  RMDIR_CMD = if exist $(BUILD_DIR) rmdir /S /Q $(BUILD_DIR)
else
  MKDIR_CMD = mkdir -p $(BUILD_DIR)
  RMDIR_CMD = rm -rf $(BUILD_DIR)
endif

# --- formatting (clang-format, style from .clang-format) ---
# Falls back to the copy bundled with the VS Code / Cursor C++ extension when
# clang-format is not on PATH. Override with: make format CLANG_FORMAT=/path/to/it
HOME_DIR      := $(subst \,/,$(USERPROFILE))
CF_CANDIDATES := $(wildcard $(HOME_DIR)/.cursor/extensions/ms-vscode.cpptools-*/LLVM/bin/clang-format.exe) \
                 $(wildcard $(HOME_DIR)/.vscode/extensions/ms-vscode.cpptools-*/LLVM/bin/clang-format.exe)
CLANG_FORMAT  ?= $(firstword $(CF_CANDIDATES) clang-format)

FORMAT_FILES := $(wildcard src/*.cpp) $(wildcard src/*.h) $(wildcard tests/*.cpp)

.PHONY: all demo smoke test test_matrix test_activations test_network test_validation clean format format-check compile_commands

all: demo

# Phase 3 smoke: load data/weights.bin, forward a zero 784x1, print digit.
# Run from repo root so the default path resolves.
smoke: demo
	$(BUILD_DIR)/demo

$(BUILD_DIR):
	$(MKDIR_CMD)

$(MATRIX_OBJ): src/Matrix.cpp src/matrix.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c src/Matrix.cpp -o $@

$(LAYER_OBJ): src/Layer.cpp src/layer.h src/matrix.h src/activations.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c src/Layer.cpp -o $@

$(NETWORK_OBJ): src/Network.cpp src/network.h src/layer.h src/matrix.h src/activations.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c src/Network.cpp -o $@

demo: $(ENGINE_OBJS) src/main.cpp src/weightloader.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/main.cpp $(ENGINE_OBJS) -o $(BUILD_DIR)/demo $(LDFLAGS)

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
