# Neural Inference Engine

A hand-written MNIST digit classifier: **PyTorch trains the model, C++ runs the
inference.** No ML libraries at runtime — every piece of forward-pass math
(matrix multiply, bias add, ReLU, argmax) is implemented from scratch.

## The goal

The point of this project is not MNIST accuracy — a stock PyTorch script solves
that in twenty lines. The point is to implement the *inference* math by hand and
prove it numerically matches a trained PyTorch baseline.

PyTorch is used for exactly two things: training the network, and exporting the
learned weights to a flat binary file. From there the C++ engine owns everything.

**Architecture:** `Input(784) → Dense+ReLU(128) → Dense+ReLU(64) → Dense(10) → argmax → digit 0-9`

**The math, per layer:**

```
z = W·x + b
a = ReLU(z)        ReLU(v) = max(0, v), element-wise
```

Weight matrices are `out × in` (so layer 1 is `128 × 784`), stored row-major in a
single flat `std::vector<float>`. Softmax is skipped at inference — `argmax` over
the raw logits gives the same answer.

Deliberately a multilayer perceptron rather than a CNN: fully-connected layers
keep the focus on the dense-layer math.

## Status

| Phase | State |
|---|---|
| 0 — PyTorch training + weight export | **Complete** — train/export pipeline, pytest suite green; measured test-set accuracy **97.33%** (`0.9733`); export layout pinned as native `out × in` (layer-1 header `128 × 784`) |
| 1 — `Matrix` | **Complete** — `test_matrix` green (construction, access, multiply, identity, add, transpose) |
| 2 — Activations / Layer / Network | **Complete** — `test_activations` and `test_network` green (ReLU, argmax traps, layer forward, chained network, predict) |
| 3 — `WeightLoader` + validation | **In progress** — `load_network` reads `data/weights.bin`; `make smoke` loads real weights and runs a forward pass. Still open: `scripts/export_test_cases.py`, `data/test_cases.bin`, and a green `test_validation` |
| 4 — CPU optimization | Not started |
| 5 — CUDA port | Not started |

The engine can load the trained weights and run inference end-to-end. It is
**not** yet validated sample-by-sample against PyTorch — that is the rest of
Phase 3. Until `test_validation` passes, do not claim “validated against a
PyTorch baseline.”

**Python baseline for Phase 3:** `0.9733` (measured on the MNIST test set).

**Next up:** write `scripts/export_test_cases.py` (normalized pixels + true label
+ PyTorch argmax per sample), generate `data/test_cases.bin`, then green
`tests/test_validation.cpp` (agreement with PyTorch ≥ 99.5%, C++ accuracy within
~0.005 of the Python baseline).

## Build

Requires a C++17 compiler and `make` (on Windows with MinGW: `mingw32-make`).
From the repo root:

```
make test_matrix        # Phase 1
make test_activations   # Phase 2
make test_network       # Phase 2
make test               # Phases 1–2
make smoke              # Phase 3 smoke: load weights.bin, forward zeros
make test_validation    # Phase 3 gate (needs test_cases.bin first)
make demo               # builds src/main.cpp
make format             # clang-format, style from .clang-format
make format-check       # report formatting violations, change nothing
make clean
```

C++ tests are framework-free: `assert()` plus a `main()` that prints one line
per test. Expected values for Phase 1–2 are computed by hand before asserts.
`make smoke` proves the loader + forward shape path on real weights; it does
**not** prove agreement with PyTorch.

Python (Phase 0), from the repo root:

```
python -m pytest tests/test_export_weights.py -v
python scripts/export_weights.py          # train + write data/weights.bin
```

## Layout

```
src/        matrix, activations, layer, network, weightloader, main
tests/      unit tests per phase, plus the Phase 3 validation gate
scripts/    export_weights.py (training + export); export_test_cases.py (todo)
data/       weights.bin (committed); MNIST raw + test_cases.bin (generated)
```

## Stack

C++17 for the engine. Python + PyTorch for training and weight export only.
A CUDA port is planned after the CPU engine is validated and optimized.
