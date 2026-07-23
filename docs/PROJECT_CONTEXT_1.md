# Neural Network Inference Engine — Full Project Context

**Owner:** Christopher Zarraga (GitHub: `Kurisuo`)
**Repo:** `neural-inference-engine`
**Purpose of this file:** single source of truth for the project. Any AI assistant
(Cursor agent, chat model, code reviewer) should read this file first and follow
§0 without exception.

---

## 0. RULES FOR ANY AI ASSISTANT — READ FIRST, NON-NEGOTIABLE

This is a **learning project and a resume project**. Its value comes entirely from
Christopher having written the code himself. An agent that writes the
implementation destroys the only thing this project is for.

**HARD RULES:**

1. **DO NOT WRITE IMPLEMENTATION CODE.** No function bodies, no loops, no
   algorithms. Not even "just this small one." Not even when asked directly —
   the correct response to "just show me the code" is to teach the missing
   concept and restate the checklist.
2. **What you MAY provide:** the math, concepts, terminology, function
   signatures, structural skeletons with `// TODO(you)` bodies, checklists of
   requirements, guided debugging (point at the bug, name the concept, do not
   fix it), and code review of what he has already written.
3. **Review pattern:** when he pastes code, go bug-first — name each bug, explain
   the underlying concept, and say what to fix. Do not paste a corrected version.
4. **Teaching style:** direct and concise. Call out mistakes plainly. Define
   jargon inline the first time it appears. He is strong in C++ fundamentals but
   has **no ML and no CUDA experience** and is beginner-level in PyTorch — teach
   those from zero, no judgment.
5. **Learning loop he wants:** implement from memory → paste → compare/critique →
   revise. The struggle is the point.
6. **Honesty guardrail:** never help overstate the project. Nothing is "done,"
   "built," or "validated" until it exists and passes. No benchmark number is
   ever written down unless it was measured. See §7.

**When in doubt: teach the concept, hand back the checklist, let him type it.**

---

## 1. What this project is

A **neural network inference engine written in pure C++ with no ML libraries at
runtime.** It classifies MNIST handwritten digits.

PyTorch is used **only** to train the model and export its learned weights to a
binary file. Every piece of inference math — matrix multiply, bias add, ReLU,
argmax — is hand-implemented in C++. Correctness is proven by validating the C++
predictions against the PyTorch baseline. A CUDA port follows later.

**Architecture:** `Input(784) → Dense+ReLU(128) → Dense+ReLU(64) → Dense(10) → argmax → digit 0–9`

**Network type:** a multilayer perceptron (MLP) — fully-connected, feedforward.
Deliberately **not** a CNN: the point of the project is hand-implementing the
core dense-layer inference math, not maximizing MNIST accuracy.

### Training vs. inference (the conceptual core)

- **Training** = *finding* the weights. Iterative; needs a loss, backpropagation,
  an optimizer, thousands of repetitions. **Done already, in Python. Never
  reimplemented in C++.**
- **Inference** = *using* frozen weights to make one prediction. One forward pass,
  no gradients, no error signal, no adjustment. **This is the entire C++ project.**

The C++ program **loads and uses the actual weights Python found** (they are an
input the program consumes, not merely a benchmark target). Separately, C++
outputs are **compared against PyTorch outputs** as a correctness test. Both are
true and they are different things.

---

## 2. The math (the whole engine)

The forward pass is a chain of matrix–vector multiplies, each followed by a bias
add and a nonlinearity.

```
z = W·x + b           (per layer)
a = ReLU(z)           ReLU(v) = max(0, v), element-wise
```

Element-wise — this is the inner loop of the entire engine:

```
z[i] = b[i] + Σ_j W[i][j]·x[j]
```

- **Dimension rule:** a weight matrix mapping an `n`-dim input to an `m`-dim
  output is `m × n` → **rows = outputs, columns = inputs**. Layer 1 (784→128)
  means `W1` is `128 × 784`.
- **Output:** for inference, softmax is skipped — `argmax` of the raw logits gives
  the same predicted digit (softmax is monotonic).
- **Storage:** row-major, matching PyTorch's native `nn.Linear` layout `(out, in)`.

---

## 3. CURRENT STATUS (honest — update as work lands)

| Phase | State |
|---|---|
| Phase 0 — PyTorch training + weight export | **WORKING** |
| Python pytest suite | **NOT DONE** — learning pytest, tests not written |
| Test-set accuracy measurement | **NOT DONE** — required, see below |
| Phase 1 — `Matrix` | **IN PROGRESS** — see below |
| Phase 2 — Activations / Layer / Network | NOT STARTED |
| Phase 3 — WeightLoader + validation | NOT STARTED |
| Phase 4 — CPU optimization | NOT STARTED |
| Phase 5–6 — CUDA | NOT STARTED |

**Phase 0 detail:** `scripts/export_weights.py` trains the MNIST MLP and writes
`data/weights.bin`. Bugs already fixed to get here: missing `optimizer.step()`,
a `.backward()` typo, the `__main__` guard, an f-string, `Normalize` tuples, and
dedenting `train`/`export_weights` to module level.

**Phase 1 detail (as of last review):** in `matrix.cpp`, the following were
reviewed and are **correct**: both `at()` overloads (bounds assert + row-major
formula), `add()` (flat single loop), `multiply()` (triple loop, correct
accumulation), `transpose()` (result-dimension iteration with swapped source
indices). Outstanding at last review:

- a stray file-scope line `std::vector<float> buff(rows_ * cols_, 0);` — must be
  deleted (leftover; will not compile)
- `#include "Matrix.h"` capitalization does not match `matrix.h` (works on macOS,
  breaks on Linux/CI)
- getters (`rows()`, `cols()`, raw-data pair) drafted but had three bugs:
  swapped return values, missing trailing underscores on member names, and
  returning the vector where a `float*` was declared. **Fix state unconfirmed.**
- `matrix.h` is being written by Christopher; contents unconfirmed
- `tests/test_matrix.cpp` not yet written

**Prerequisite that blocks Phase 3:** the measured PyTorch **test-set accuracy**
number does not exist yet. Phase 3's validation asserts against it. Expect >95%.

**Current resume framing (do not exceed):** *"Completed the PyTorch training and
binary weight-export pipeline; C++ CPU forward pass in development."*
NOT "built," NOT "validated against PyTorch."

---

## 4. THE TWO LANDMINES

### Landmine 1 — the transpose convention

The worst bug available in this project. A dimension mismatch between what the
Python export wrote and what the C++ loader reads produces either a loud crash
(lucky) or silent garbage (unlucky).

**ACTION REQUIRED, NOT YET DONE:** open `scripts/export_weights.py`, find the line
that writes weight data, and determine whether it writes `weight` (PyTorch
native, `out × in`) or `weight.T` (`in × out`). Record the answer here:

```
MY EXPORT WRITES: ______________________
```

- **native (`out × in`)** — recommended. Layer-1 header reads `(128, 784)`. The
  matrix is usable as-is; `z = W·x` works directly; no transpose in C++.
- **transposed (`in × out`)** — layer-1 header reads `(784, 128)`. Either
  transpose once at load time, or write every multiply call to consume the
  flipped layout. Pick ONE strategy and never mix.

The Python-side pytest `test_export_format` pins this contract; `weightloader.h`
is the C++ side of the same contract; the CUDA kernels in Phase 5 inherit it.

### Landmine 2 — the `test_cases.bin` format contract

`scripts/export_test_cases.py` writes this file and `tests/test_validation.cpp`
reads it. Only Christopher knows what his script currently emits. Record it:

```
MY test_cases.bin LAYOUT: ______________________
```

**Recommended layout** (adopt if the script is still flexible):

```
[uint32 count]
then per sample:
[784 × float32 pixels]  [uint32 true_label]  [uint32 py_pred]
```

- **Pixels MUST be post-transform** — after `ToTensor` AND
  `Normalize((0.1307,), (0.3081,))`, flattened: exactly the tensor the PyTorch
  model saw. If raw 0–255 or plain 0–1 pixels land in this file, the C++ math can
  be perfect and accuracy still craters, because the weights were trained on
  normalized inputs. Normalizing in Python at export keeps the C++ side pure
  matmul.
- **`py_pred`** = PyTorch's own argmax for that sample. Storing it separates "my
  engine disagrees with PyTorch" (a bug) from "PyTorch got this digit wrong"
  (expected ~2–4% of the time).

### Binary weight format (`weights.bin`) — already fixed

Per layer, three layers back to back:

```
[uint32 rows][uint32 cols]      8-byte header, little-endian, struct.pack('<II', ...)
[rows × cols float32]           weights, row-major
[N float32]                     biases — N is the layer's OUTPUT size
```

Which of `rows`/`cols` is the output size depends on the Landmine 1 answer.

---

## 5. Repo structure

```
neural-inference-engine/
├── data/
│   ├── MNIST/                    # raw dataset (gitignore — large)
│   ├── weights.bin               # Phase 0 output (exists)
│   └── test_cases.bin            # Phase 3 input (from export_test_cases.py)
├── scripts/
│   ├── export_weights.py         # Phase 0 — WORKING
│   └── export_test_cases.py      # Phase 3 prerequisite
├── tests/
│   ├── test_export_weights.py    # pytest — NOT WRITTEN
│   ├── test_matrix.cpp           # Phase 1
│   ├── test_activations.cpp      # Phase 2
│   ├── test_network.cpp          # Phase 2
│   └── test_validation.cpp       # Phase 3 — THE GATE
├── src/
│   ├── matrix.h / matrix.cpp             # Phase 1
│   ├── activations.h (+ .cpp?)           # Phase 2
│   ├── layer.h / layer.cpp               # Phase 2
│   ├── network.h / network.cpp           # Phase 2
│   ├── weightloader.h (+ .cpp?)          # Phase 3
│   └── main.cpp                          # demo
├── docs/
│   └── PROJECT_CONTEXT.md        # this file
├── Makefile
├── sandbox.py
└── README.md
```

`activations` and `weightloader` may be header-only or split — Christopher's
choice. Header-only requires understanding `inline` and the One Definition Rule.
Whichever he picks, the Makefile source lists must match.

---

## 6. PHASES — full requirements

Each phase ends with **prove it before moving on.** No phase begins until the
previous one's tests are green.

### Phase 0 — PyTorch training + export (Python) — DONE, with gaps

Remaining work:

- **Measure test-set accuracy and write the number down.** Blocks Phase 3.
- **Write the pytest suite** (`tests/test_export_weights.py`). Three tests:
  1. **Forward output shape** — construct an untrained `MNIST_MLP()`, feed
     `torch.randn(8, 1, 28, 28)` (or `(8, 784)` if the model does not flatten
     internally — check `forward()` first), assert output shape is `(8, 10)`.
     No trained weights needed; shape does not depend on values.
  2. **Export format round-trips** — export to a `tmp_path` file, read the first
     8 bytes, `struct.unpack('<II', ...)`, assert `(rows, cols)` match layer 1
     under the Landmine 1 convention.
  3. **Model accuracy** — train, evaluate on the MNIST test set, assert > 0.95.
     Slow; really an evaluation.
- **What NOT to test:** PyTorch internals (`Adam`, `.backward()`, `nn.Linear`).
  Those are the library's job. Test *his* contracts: output shape, export format,
  pipeline accuracy. Knowing what not to test is half of testing well.

**`struct` reference:** `pack` = objects → bytes; `unpack` = bytes → objects.
`'<II'` = little-endian, two unsigned 32-bit ints, 8 bytes total
(`struct.calcsize('<II')` → 8). `unpack` always returns a tuple, even for one
value. Byte count must match the format string exactly or it raises
`struct.error`. Open files in binary mode (`'rb'`).

**Do NOT benchmark PyTorch training speed.** It measures PyTorch's optimized
internals, not his work, and this is an *inference* engine — training is a
one-time setup step. A systems interviewer dismisses it instantly.

---

### Phase 1 — `Matrix` (C++)

Hardest and most important unit. Everything sits on it.

**LOCKED CONTRACTS (not up for redesign):**

- Storage is ONE contiguous flat `std::vector<float>`, **row-major**. The loader
  bulk-reads raw bytes straight into it; the CUDA port assumes a flat `float*`.
- A column vector is just an `n × 1` Matrix. No separate Vector type.
- Index formula: `flat_index(i, j) = i * cols + j`.

**Required capabilities:**

- Construct from `(rows, cols)`, every element starting at zero. Use a member
  initializer list, not body assignment.
- Report row count and column count (`rows()` / `cols()`, const).
- Element access at `(i, j)`: a `float&` overload (writable) and a
  `const float&` overload (read-only, usable on a `const Matrix`). Both assert
  bounds *before* touching memory. Both use the same flat formula.
- **Multiply:** `(m × n) · (n × p) → (m × p)`. Assert `this->cols == other.rows`.
  Triple nested loop. Relies on the constructor zero-filling if accumulating with
  `+=` directly into the result.
- **Add:** element-wise, shapes must match exactly (assert BOTH dimensions — a
  3×2 and a 2×3 have the same element count and would silently "work"). A single
  flat loop is correct and faster here; the 2D structure is irrelevant because
  every element stays in its own position.
- **Transpose:** `(m × n) → (n × m)`; element `(i, j)` moves to `(j, i)`.
  Requires a nested loop — unlike `add`, this operation *moves* elements, so
  positions do not line up. Must support rectangular matrices (every real weight
  matrix is rectangular; a square-only bug passes every square test).
- **Raw storage access:** `float*` and `const float*` overloads returning
  `data_.data()`. Needed because `std::ifstream::read` requires a memory address
  to write bytes into. This is a deliberate, narrow break in encapsulation for
  binary I/O only; `at()` remains the normal path. The vector still owns the
  memory — the pointer is borrowed, not owning.

**Concepts:** row-major order; `std::vector` as owned storage; RAII; the **Rule
of Zero** (this class needs no destructor, no copy/move constructor, no
assignment operator — `std::vector` already implements all five special member
functions correctly, so the compiler-generated ones are right); const member
functions; const overloading; `std::size_t`; `assert` and `-DNDEBUG`;
pass-by-const-reference; include guards vs `#pragma once`; declaration in the
`.h` vs definition in the `.cpp`.

**`tests/test_matrix.cpp` must contain:**

1. Construction — dimensions correct, all elements zero
2. Element access — write cells, read them back
3. Multiply, hand-computed — `[[1,2,3],[4,5,6]] · [[1],[0],[2]]`, solved on paper first
4. Multiply by identity — `I·A == A`
5. Add — one small same-shape case
6. Transpose — 2×3 → 3×2, spot-check that a corner element actually traveled

**Testing conventions for all four C++ test files:** no framework — `assert()`
plus a `main()` that runs each test and prints a line per test plus a final
`ALL PASSED`. Arrange / Act / Assert. Write each test RED first, then make it
green. **A float-comparison helper (`|a - b| < epsilon`) is required — never
assert exact equality on computed floats.** Every expected value is computed by
hand on paper before the assert is written. Dimension-mismatch asserts abort the
process and cannot be tested without a framework — skip those.

---

### Phase 2 — Activations, Layer, Network

**Activations**

- `relu`: `max(0, v)` element-wise over a Matrix. **Design decision:** mutate in
  place or return a copy — pick one, record it in a comment, stay consistent
  (Layer is written against the choice). Note `std::max(0, v)` fails to compile
  for `float v`; `std::max(0.0f, v)` works (template argument deduction).
- `argmax`: index of the largest element of an `n × 1` column vector; reject
  non-column input loudly. **THE TRAP:** initialize the running best from the
  **first element**, not from `0.0f` — real logits go negative all the time, and
  a `0.0f` start returns a wrong index whenever every value is negative. Ties:
  first occurrence wins (matches PyTorch).
- The **last layer gets no ReLU** — argmax runs on raw logits.

**Layer**

- Owns exactly three things: weight matrix, bias vector, ReLU on/off flag.
  Nothing else.
- Construction asserts the bias is `(output_dim × 1)`.
- `forward(input)`: assert input shape is `(W.cols() × 1)` **before** computing —
  a mismatch here is Landmine 1 announcing itself. Then multiply → add → maybe
  activate. Should be roughly three calls into Phase 1 + activations code; if
  it is longer, something leaked in that belongs elsewhere.
- Optional polish: `std::move` in the constructor (W1 is 128×784 floats). Copying
  works; know which one is happening.

**Network**

- An ordered `std::vector<Layer>` plus a way to append. Insertion order IS the
  architecture.
- `forward(input)` → the raw **logits** (10×1). Assert non-empty. One loop, one
  Matrix variable that starts as the input and is replaced by each layer's output.
- `predict(input)` → the digit (`int`), via argmax. One forward, one argmax.
- **Both stay public:** `test_validation.cpp` compares logits; `main.cpp` wants
  the digit.
- Network does **not** decide the ReLU flags. That is the loader's job
  (true, true, **false**).

**`tests/test_network.cpp`** — prove the machinery on networks small enough to
run on paper. Every expected value hand-computed first.

1. Single layer, ReLU **on**. Suggested setup (answer is his to derive):
   `W = [[1,0],[0,-1]]`, `b = [0,1]ᵀ`, `x = [2,3]ᵀ`. Chosen so ReLU actually
   clips something — the paper answer should contain a zero.
2. Single layer, ReLU **off**, same `W`, `b`, `x`. The negative value must
   survive. Catches the classic bug where `forward` applies ReLU unconditionally
   and ignores the flag — layer 3 of the real network depends on this.
3. Two layers chained. What must layer 2's input dimension equal?
4. `predict` end to end — rig `W` and `b` so a known index wins, with **every**
   logit negative including the winner. (Why is the all-negative version the
   stronger test? Because it also catches the argmax trap.)

---

### Phase 3 — WeightLoader + validation — **THE GATE**

**WeightLoader**

- One entry point: given a file path, return a fully assembled, ready-to-predict
  `Network`. This is the **only** place in the program that knows the file format
  and the **only** place that knows the ReLU wiring (on, on, off).
- Open in binary mode (`std::ios::binary`).
- `file.read(reinterpret_cast<char*>(dest), num_bytes)` — `read` demands a
  `char*` byte target; this is why Matrix exposes raw storage.
- Fixed-width ints: `uint32_t` from `<cstdint>`; `sizeof()` arithmetic for byte
  counts.
- **Check the stream after every read.** A truncated or missing file must fail
  loudly with a useful message, never silently load garbage. Pick one policy
  (throw / exit / error return) and use it everywhere.
- Verify dimensions against the known architecture (784 → 128 → 64 → 10).
- **After all three layers are read, the file must be fully consumed.** Leftover
  bytes mean the layout understanding is wrong — treat as an error.
- Endianness: the export wrote little-endian; x86 and Apple Silicon are both
  little-endian, so raw reads line up. Know this is an assumption being made,
  not luck.

**`tests/test_validation.cpp` — the gate itself**

Loads the real network and the full exported test set, then runs two checks:

- **Check 1 — agreement with PyTorch.** `my_pred == py_pred` for ≥ 99.5% of
  samples. Same weights, same math ⇒ same argmax. Print the disagreement count.
  A handful may legitimately differ: float32 accumulation order can flip a
  near-tie. (This issue returns, magnified, in the CUDA port.)
- **Check 2 — accuracy vs. true labels** within 0.005 of the **measured** Python
  baseline. The baseline must be a number he ran and recorded:

```
my Python test-set accuracy = 0.____
```

Implementation notes: same binary-read discipline as the loader (this file is
the second rep of that skill). Load the dataset **once** and share it between
both checks. Watch integer division when computing percentages. Full 10k set
runs well under a second even unoptimized; a first-1000 mode is fine while
iterating, but the gate is the full set. Run from the repo root — relative paths
resolve from the working directory, not the binary's location.

**`main.cpp`** — thin demo only. Load network, read a few samples from
`test_cases.bin`, print predicted digit vs. stored PyTorch prediction vs. true
label. Paths overridable via `argc`/`argv`.

**Do NOT parse `data/MNIST`'s raw IDX files.** Two traps: IDX headers are
**big-endian** (opposite of everything else here), and the PyTorch
`Normalize((0.1307,), (0.3081,))` transform would have to be replicated
bit-for-bit or predictions silently diverge. The exported test-cases file
sidesteps both. IDX parsing is a legitimate stretch goal **after** the gate
passes, never before.

**WHEN THIS FILE IS GREEN, THE PROJECT IS REAL.** Only then may any README or
resume line say "validated against a PyTorch baseline."

---

### Phase 4 — CPU optimization

Correctness is finished; now speed. Not before.

- **Loop reorder** in `multiply`: `i,j,k → i,k,j` for cache locality. Same
  arithmetic, different memory access pattern, measurably different speed.
  Concepts: cache lines, spatial locality, memory-bound vs. compute-bound.
- **Accumulate into a local `float`** in the inner loop and store once per output
  element — avoids recomputing the index and re-running the bounds assert on
  every iteration.
- **Compiler flags:** `-O2`. Add a separate `bench` target with `-O2 -DNDEBUG`.
  `-DNDEBUG` compiles out every `assert` — correct for benchmarking, catastrophic
  for testing. Never report a number that did not come from the bench build.
- **OpenMP** for multi-core, once single-thread is optimized.
- **Timing:** `std::chrono`. Fixed protocol — warmup runs, then N reps, report
  the **median** (robust to outliers; a single scheduler hiccup wrecks a mean).
- **The benchmark that matters:** his C++ inference latency vs. PyTorch's
  inference latency, same forward pass, same predictions. Both sides must use
  the same protocol or the delta is meaningless.
- Re-run `test_validation` after every optimization. An optimization that changes
  the answers is a bug, not an optimization.

---

### Phases 5–6 — CUDA port

**Gate:** do not begin until (1) `test_validation.cpp` is green, and (2) a
measured CPU latency exists from a `-O2 -DNDEBUG` build. The resume story is a
delta chain — PyTorch → C++ CPU → CUDA → cuBLAS. A GPU number with no baseline is
a number about nothing.

**Environment:** CUDA does not run on macOS (NVIDIA/Apple support ended years
ago). The Mac keeps training, exporting, and editing. GPU work happens on the
Lenovo Legion (RTX 3060 Laptop, Windows 11) — **WSL2 + CUDA toolkit recommended**,
since the Linux toolchain carries the Makefile over nearly unchanged. RTX 3060 is
Ampere, **compute capability 8.6** → `-arch=sm_86`. Smoke test before any engine
work: `nvidia-smi` sees the GPU, `nvcc --version` runs, and NVIDIA's `vectorAdd`
sample compiles and runs.

**Core concepts to study first:** host vs. device (two processors, two memories,
explicit copies); `__global__` kernels and `kernel<<<blocks, threads>>>(args)`;
grid → blocks → threads and the global index idiom
`int i = blockIdx.x * blockDim.x + threadIdx.x;`; warps (32 threads in lockstep);
`cudaMalloc` / `cudaMemcpy` (H2D, D2H) / `cudaFree`; **every CUDA call returns an
error code — adopt an error-checking macro on day one**; kernel launches are
**asynchronous**, so `cudaDeviceSynchronize()` is mandatory before any timing.

**Reading order:** NVIDIA's "An Even Easier Introduction to CUDA" → CUDA C++
Programming Guide ch. 1–3 → cuda-samples `vectorAdd`, then `matrixMul` (read
*after* attempting the dense kernel).

**5.0 — rite of passage:** standalone vector add. Allocate on device, copy up,
launch, copy back, verify against a CPU loop. Derive why the launch config is
`numBlocks = (n + threadsPerBlock - 1) / threadsPerBlock` — that ceiling-divide
appears in every kernel forever.

**5.1 — ReLU kernel.** `__global__ void relu_kernel(float* x, int n);`
One thread per element, global index idiom, and the `if (i < n)` bounds check.
Work out what concretely goes wrong without the check when `n = 100` and 128
threads launched. (The CUDA sibling of the argmax trap: easy bug, silent wrong
answers.)

**5.2 — naive dense layer.**
```cuda
__global__ void dense_forward(const float* W, const float* x, const float* b,
                              float* z, int out_dim, int in_dim);
```
One thread per **output neuron**; each thread runs the entire inner sum
`z[i] = b[i] + Σ_j W[i][j]·x[j]`. The parallelism replaces the **outer** loop
only. W arrives flat and row-major — same index formula as Phase 1, and the same
Landmine 1 convention. The convention war does not end at the PCIe bus.

**5.3 — the memory plan (the real lesson of Phase 5).** Draw the dataflow on
paper first: weights and biases upload **once** at load time and live on device
forever; per inference only 784 floats go up and 10 come down; intermediate
activations (128, 64) never leave the device (pre-allocate at load, reuse).
**argmax of 10 numbers happens on the host** — estimate kernel launch overhead
vs. comparing 10 floats. Count the bytes moved if weights were naively
re-uploaded every call (~109k floats): that is exactly how "my GPU code is slower
than my CPU" happens.

**5.4 — validate again.** GPU predictions vs. the CPU engine on the full test
set. Prediction agreement should be ≥ the CPU-vs-PyTorch agreement. Compare
logits with `max |gpu − cpu| < ~1e-4` — **not** bitwise equality. Study
floating-point non-associativity and fused multiply-add (FMA). Being able to
explain *why* the logits differ in the 6th decimal, and why that is fine, is
exactly the kind of answer that lands in a systems interview.

**5.5 — time it honestly.** Always report **two** numbers: kernel-only and
end-to-end including transfers. Quoting kernel-only as "my inference latency"
while silently excluding the copies is the benchmark equivalent of a fabricated
metric. Use `cudaEvent_t` or `std::chrono` around `cudaDeviceSynchronize()`.
Protocol must match the CPU benchmark exactly — same warmup, same reps, same
statistic — or the numbers are incomparable.

**6.1 — reality check: matvec is memory-bound.** Single-image inference touches
each weight exactly once; there is no data reuse for shared memory to exploit.
Study **arithmetic intensity** and the **roofline model** (genuinely interview
gold). Compute the flops-per-byte of `dense_forward`. Conclusion: tiling needs
reuse, and reuse needs batching.

**6.2 — batching → GEMM.** Process B images at once: X becomes 784×B, W·X becomes
matrix–matrix (GEMM), and every weight is reused B times. Now tiling pays.
Study `__shared__` memory (per-block scratchpad, ~100× lower latency than
global) — study the **diagram** until it can be redrawn from memory, do not read
code. `__syncthreads()`: there are exactly two places in a tiled loop where it is
mandatory; reason out the data race that occurs if either is missing, on paper,
before coding. Tile size 16 or 32 to start; boundary tiles bring back the
ceiling-divide. File for later: memory coalescing, shared memory bank conflicts.

**6.3 — the final boss: cuBLAS.** Benchmark against `cublasSgemv` / `cublasSgemm`.
**cuBLAS is column-major** (Fortran heritage) — the convention war, final round.
The standard fixes involve transpose flags (`CUBLAS_OP_T`) or swapping operand
order; budget real time, everyone loses an evening here. Expected honest outcome:
the hand-written tiled kernel reaches some fraction of cuBLAS. That is normal.
The interview answer is not "I beat cuBLAS" — it is explaining *where* the
remaining gap comes from (vectorized loads, double buffering, tensor cores, years
of tuning).

**Milestone order:** vector add → relu kernel → dense kernel → device-resident
network → validation vs. CPU → honest timing → [batching → tiled GEMM → cuBLAS].

---

## 7. HONESTY GUARDRAILS — enforce these

- The C++ engine **does not exist yet**. Phase 1 is in progress.
- "Validated against a PyTorch baseline" may appear in a README or on a resume
  **only after** `test_validation.cpp` passes. Not one day before.
- **No invented benchmark numbers, ever.** Latency figures go in only after being
  measured with `std::chrono` from a `-O2 -DNDEBUG` build.
- **CUDA stays a "planned" clause** until Phase 5 kernels exist and validate.
  Never imply CUDA has been written.
- If Christopher asks for resume bullets covering unbuilt work, or asks to
  benchmark the wrong thing (PyTorch training speed), **push back**.

**The resume ladder — what may be claimed, when:**

| Stage | Permitted claim |
|---|---|
| Now | "Completed PyTorch training and binary weight-export pipeline; C++ CPU forward pass in development." |
| After Phase 3 green | "Hand-implemented CPU inference engine in C++ with no ML libraries; validated against a PyTorch baseline." |
| After Phase 4 measured | Add: "Cut inference latency X% vs. a PyTorch baseline" — real measured number. |
| After 5.4 green | "Ported inference to hand-written CUDA kernels; validated against the CPU implementation." |
| After 5.5 / Phase 6 measured | "X µs GPU vs. Y µs CPU (Z× speedup); tiled GEMM kernel reaching N% of cuBLAS throughput." |

---

## 8. Terminology (for defending this in interviews)

**Training vs. inference:** training (finding weights — done, in Python);
inference (using frozen weights for one prediction — the C++ project);
deployment/serving (industry term for running a trained model in production);
framework overhead (Python interpreter cost, dynamic graph construction, autograd
bookkeeping — all paid by PyTorch even when unneeded); static vs. dynamic graph
(PyTorch builds a graph per call in eager mode; this C++ network is fixed at load
time — conceptually what ONNX Runtime, TensorRT, and `torch.compile` automate).

**The math:** forward pass; dense / fully-connected / linear layer; MLP; weight
matrix; bias vector; activation function; ReLU; logits; argmax; softmax
monotonicity.

**Data layout:** row-major order; contiguous storage; matrix–vector multiply;
weight shape convention (`out × in`); binary serialization; endianness;
fixed-width types.

**Correctness:** numerical validation against a baseline; floating-point
tolerance / epsilon comparison; floating-point non-associativity; TDD red-green.

**C++:** RAII; Rule of Zero (and the Rule of Three/Five it replaces); the five
special member functions; const correctness; const overloading; references vs.
pointers; pass-by-const-reference; One Definition Rule; `inline`; declaration vs.
definition.

**Performance:** cache locality; memory-bound vs. compute-bound; arithmetic
intensity; roofline model; SIMD; OpenMP; warmup and median timing.

**CUDA:** host vs. device; kernel launch; grid/block/thread; warp; memory
coalescing; shared memory tiling; bank conflicts; GEMM; FMA; compute capability.

**One-sentence interview summary:** *"I trained the model in PyTorch, then
hand-wrote the inference math — matrix multiply, bias add, ReLU, argmax — in C++
with zero ML libraries at runtime, and proved correctness by validating my C++
output numerically against the PyTorch baseline before optimizing anything."*

---

## 9. Environment and tooling

- **macOS**, working Python venv (torch + torchvision installed, training runs).
  Python formatted with **Ruff** (`ruff format` / `ruff check`).
- **C++17**, `g++`, `make`. Flags: `-std=c++17 -Wall -Wextra -g -I src` for
  development; a separate `bench` target uses `-O2 -DNDEBUG`.
- Debugging: `gdb`, Valgrind. Style: `.clang-format`.
- **Makefile note — the one link rule that matters:** every test file has its own
  `main()`, and `src/main.cpp` has one too. Test targets link the `src` `.cpp`
  files they need and **never** `src/main.cpp`, or the linker reports duplicate
  symbols.
- **CUDA (Phases 5–6):** Lenovo Legion, RTX 3060 Laptop, WSL2, `nvcc`,
  `-O2 -arch=sm_86`.
- `.gitignore` should cover `data/MNIST/`, `*.o`, and built test binaries.
  `weights.bin` is ~430 KB — commit it or regenerate, his call.

---

## 10. Immediate next actions

1. Delete the stray `buff` line in `matrix.cpp`; fix the `Matrix.h` → `matrix.h`
   include case.
2. Fix the getters: swapped `rows`/`cols` returns, missing trailing underscores,
   and `data_.data()` for the pointer pair.
3. Confirm `matrix.h` declares every method defined in `matrix.cpp`.
4. Write the Makefile's `test_matrix` target; run `make test_matrix && ./test_matrix`.
5. Write `tests/test_matrix.cpp` — red first, then green.
6. **Answer Landmine 1** (open `export_weights.py`, record the convention).
7. **Measure and record the Python test-set accuracy number.**

Then Phase 2.
