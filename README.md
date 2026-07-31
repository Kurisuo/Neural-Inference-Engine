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
| 0 — PyTorch training + weight export | **Complete** — train/export pipeline, pytest suite green; export layout pinned as native `out × in` (layer-1 header `128 × 784`). Note: `test_model_accuracy` trains a *fresh* model, so its number (`0.9733` on one run) describes that run only — never the exported `weights.bin` |
| 1 — `Matrix` | **Complete** — `test_matrix` green (construction, access, multiply, identity, add, transpose) |
| 2 — Activations / Layer / Network | **Complete** — `test_activations` and `test_network` green (ReLU, argmax traps, layer forward, chained network, predict) |
| 3 — `WeightLoader` + validation | **Complete** — `load_network` + `test_validation` green on full MNIST test set (see measured results below) |
| 4 — CPU optimization | Not started |
| 5 — CUDA port | Not started |

**Phase 3 gate passed.** The C++ engine is validated sample-by-sample against a
PyTorch baseline on all 10,000 MNIST test images.

### Measured Phase 3 results

Host: Apple M5 (arm64), single-threaded. Same `data/weights.bin` +
`data/test_cases.bin` as `make test_validation`.

| Metric | Value |
|---|---|
| PyTorch agreement (`my_pred == py_pred`) | **100%** (10,000 / 10,000) |
| C++ test accuracy (`my_pred == true_label`) | **96.94%** (9,694 / 10,000) |
| PyTorch accuracy, same model (`py_pred == true_label`) | **96.94%** (9,694 / 10,000) |
| Difference | **exactly 0** — asserted as equality, not tolerance |
| Throughput (`-O2`) | **~24k images/s** (~0.041 ms/image) |
| Throughput (`-O0`) | **~1.2k images/s** (~0.83 ms/image) |

The baseline is **derived at runtime** from `test_cases.bin` by counting
`py_prediction == true_label`, so it always describes the exact model in
`weights.bin`. An earlier version of the gate hardcoded `0.9733` from a
*separate* training run — 39 images away from the model under test — and
passed a 0.005 tolerance by only 0.0011. Perfect argmax agreement forces the
two correct-counts to be identical, so the test now asserts exact equality and
the tolerance is only a fallback for a future deliberate FP tradeoff.

Naive triple-loop matmul — no SIMD, tiling, or multithreading yet (Phase 4).

**Resume-ready claim (earned):** *Built a pure C++ MNIST MLP inference engine
with no ML libraries at runtime; validated 100% argmax agreement with PyTorch on
the 10k-image test set, matching the reference model's accuracy exactly
(9,694/10,000 for both); ~24k images/s single-threaded at `-O2` on Apple M5
before CPU optimization.*

**Next up:** Phase 4 — CPU optimization (cache-friendly matmul, SIMD / OpenMP as
appropriate), with before/after numbers against the Phase 3 baseline above.

## Build

Requires a C++17 compiler and `make` (on Windows with MinGW: `mingw32-make`).
From the repo root:

```
make test_matrix        # Phase 1
make test_activations   # Phase 2
make test_network       # Phase 2
make test               # Phases 1–2
make test_validation    # Phase 3 gate (needs data/test_cases.bin)
make bench              # Phase 4 throughput + agreement (src/main.cpp)
make format             # clang-format, style from .clang-format
make format-check       # report formatting violations, change nothing
make clean
```

Two build configurations, deliberately kept apart:

| Target | Flags | Asserts | Purpose |
|---|---|---|---|
| tests | `-O2` | **on** | correctness must stay checkable |
| `bench` | `-O2 -DNDEBUG` | **off** | honest throughput |

`-DNDEBUG` matters because `Matrix::at()` runs two assert comparisons per
element access and the inner loop does ~109k multiply-accumulates per image —
that cost must not appear in a quoted throughput number. It must equally never
be set for the tests, since `assert()` compiled out makes `test_validation`
pass vacuously.

C++ tests are framework-free: `assert()` plus a `main()` that prints one line
per test. Expected values for Phase 1–2 are computed by hand before asserts.
`make test_validation` proves agreement with PyTorch and accuracy vs baseline.

Python (Phase 0), from the repo root:

```
python -m pytest tests/test_export_weights.py -v
python scripts/export_weights.py          # train + write data/weights.bin
python scripts/export_test_cases.py       # write data/test_cases.bin
```

## Layout

```
src/        matrix, activations, layer, network, weightloader; main = Phase 4 bench
tests/      unit tests per phase, plus the Phase 3 validation gate
scripts/    export_weights.py; export_test_cases.py
data/       weights.bin (committed); MNIST raw + test_cases.bin (generated)
```

## Stack

C++17 for the engine. Python + PyTorch for training and weight export only.
A CUDA port is planned after the CPU engine is optimized.
