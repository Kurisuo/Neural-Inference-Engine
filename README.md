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
| 0 — PyTorch training + weight export | Pipeline works end to end. Outstanding: pytest suite, measured test-set accuracy |
| 1 — `Matrix` | **Complete** — `test_matrix` green (construction, access, multiply, identity, add, transpose) |
| 2 — Activations / Layer / Network | Code written and compiling. **Tests not yet written** — `test_activations` and `test_network` are still placeholders |
| 3 — `WeightLoader` + validation | Not started — this is the correctness gate |
| 4 — CPU optimization | Not started |
| 5 — CUDA port | Not started |

Nothing here is described as validated yet. Phase 3 is the gate: it loads the
real exported weights, runs the full MNIST test set through the C++ engine, and
compares predictions against PyTorch's. Until that passes, the engine is
unproven on real data.

**Next up:** write the Phase 2 tests. Both files prove the machinery on networks
small enough to compute on paper — a single layer with ReLU on, the same layer
with ReLU off (the negative value must survive, since the output layer has no
activation), two layers chained, and `predict` end to end.

## Build

Requires a C++17 compiler and `make`. From the repo root:

```
make test_matrix        # Phase 1 unit tests
make test_activations   # Phase 2
make test_network       # Phase 2
make test               # all of the above
make demo               # builds src/main.cpp
make format             # clang-format, style from .clang-format
make format-check       # report formatting violations, change nothing
make clean
```

Tests are framework-free: `assert()` plus a `main()` that prints one line per
test. Every expected value is computed by hand before the assertion is written.

## Layout

```
src/        matrix, activations, layer, network, weightloader, main
tests/      one test file per unit, plus the Phase 3 validation gate
scripts/    export_weights.py (training + export), export_test_cases.py
data/       weights.bin (committed); MNIST raw + test_cases.bin (generated)
```

## Stack

C++17 for the engine. Python + PyTorch for training and weight export only.
A CUDA port is planned after the CPU engine is validated and optimized.
