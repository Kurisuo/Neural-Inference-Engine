#include <cassert>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "matrix.h"
#include "network.h"
#include "weightloader.h"

/* ========================= STOP — READ FIRST =========================
 * THE FILE FORMAT CONTRACT (landmine #2 of this project, right behind
 * the transpose convention).
 *
 * This test reads data/test_cases.bin, written by your
 * scripts/export_test_cases.py. I do not know what your script writes —
 * YOU wrote it. So before any code here:
 *
 *   1. Open scripts/export_test_cases.py.
 *   2. Write down, byte by byte, what it emits. Pin it here:
 *
 *        MY test_cases.bin LAYOUT: _______________________________
 *
 *   3. If your layout differs from the recommended one below, either
 *      adapt the reader here or change the Python — but the SAME layout
 *      must be written down in BOTH files. This is a Day-1 interface
 *      contract, exactly like your VeriFi chunks.jsonl.
 *
 * Recommended layout (adopt it if your script is still flexible):
 *      [uint32 count]
 *      then per sample:
 *      [784 x float32 pixels]  [uint32 true_label]  [uint32 py_pred]
 *
 *   - pixels MUST be POST-transform — i.e. after ToTensor AND
 *     Normalize((0.1307,), (0.3081,)), flattened, exactly the tensor
 *     your PyTorch model saw. If raw 0–255 or plain 0–1 pixels land in
 *     this file, your C++ math can be PERFECT and accuracy still
 *     craters, because the weights were trained on normalized inputs.
 *     Normalizing in Python at export keeps the C++ side pure matmul.
 *   - py_pred = PyTorch's own argmax for that sample. Storing it lets
 *     you separate "my engine disagrees with PyTorch" (a bug) from
 *     "PyTorch itself got this digit wrong" (expected ~2–4% of the time).
 * =====================================================================
 *
 * ============================ STUDY BANK =============================
 * PHASE 3 — THE GATE. Context doc §4: "when this passes, the project is
 * real." Until this file is green, nothing may claim "validated against
 * a PyTorch baseline" — not the README, not the resume. After it's
 * green, that exact phrase is earned.
 *
 * Concepts (deliberately the same skills as weightloader.h — this file
 * is your second rep of C++ binary input):
 *   - std::ifstream + std::ios::binary, read() into buffers via
 *     reinterpret_cast<char*>, uint32_t from <cstdint>, stream checks
 *     after EVERY read. All covered in weightloader.h's study bank.
 *   - Filling a Matrix from a float buffer: 784 floats -> a 784x1
 *     Matrix. THINK: loop with at(i, 0), or memcpy-style into the
 *     storage — which fits the API you actually built?
 *   - Integer counters + percentages: watch int division. THINK: what
 *     does 9712 / 10000 evaluate to in int math?
 *
 * WHAT THIS TEST MEASURES (two levels):
 *   Level 1 (required): AGREEMENT WITH PYTORCH.
 *     my_pred == py_pred for (very nearly) every sample. This is the
 *     real validation: same weights, same math => same argmax. Target:
 *     > 99.5% agreement. THINK: why might a handful legitimately differ?
 *     (float32 accumulation order can flip a near-tie — foreshadowing:
 *     this exact issue returns in the CUDA port, magnified.)
 *   Level 2 (also required): ACCURACY vs true labels ≈ your Python
 *     number. Fill in the baseline you MEASURED (no recalling, no
 *     rounding up):
 *
 *         // const double PYTHON_BASELINE = 0.____; // <- measured, §5
 *
 *     Assert |cpp_accuracy - PYTHON_BASELINE| < 0.005. If you never
 *     printed test-set accuracy in Python, that's a prerequisite —
 *     it's pytest test #3 from your plan, and this assert has no
 *     number without it.
 *
 * PACING: full 10k test set should run in well under a second at -O0.
 * If iterating, a first-1000 mode is fine — but the GATE is the full set.
 * RUN FROM REPO ROOT: relative paths (see main.cpp's gotcha).
 * ===================================================================== */

// TODO(you): a small struct for one sample (pixels + labels) keeps the
// loader readable. THINK: struct vs three parallel vectors — either
// works; which reads better?

// TODO(you): loader function:
//   read count -> loop: read 784 floats, read label(s) -> store.
//   Fail loudly on any short read. Sanity check: after the loop, are
//   you at EOF? Leftover bytes = your layout note above is wrong.

typedef uint32_t u32;


struct Sample {

    std::vector<float> pixels(784);
    u32 true_label;
    u32 py_prediction;

};


static std::vector<Sample> read_into_test_cases(const std::string& path) { 


    std::ifstream read_file(path, std::ios::binary);
    if(!read_file) fail("failed on read_file: LINE x - x");

    Sample sample_; 

    //images count ~10000
    u32 count = 0;
    read_file.read(reinterpret_cast<char*>(std::move(count)), sizeof(count));

    for(u32 i = 0; i < count; i++) {
        //access pixel bytes
        read_file.read(reinterpret_cast<char*>(sample_.pixels.data()), sizeof(float) * pixels.size());
        if(!read_file) fail("failed to read pixels: LINE ");
        //access true_label bytes
        read_file.read(reinterpret_cast<char*>(&Sample.true_label), sizeof(Sample.true_label));
        if(!read_file) fail("failed to read true_label: LINE ");
        //access py_prediction bytes
        read_file.read(reinterpret_cast<char*>(&Sample.py_prediction), sizeof(Sample.py_prediction));
        if(!read_file) fail("failed to read py_prediction");
    
    }

    assert_extra_byte(read_file);

    return Sample;
}



static void test_agreement_with_pytorch() {
    // Arrange: load_network("data/weights.bin"); load data/test_cases.bin.
    // Act: predict every sample; count my_pred == py_pred.
    // Assert: agreement > 0.995 of samples. Print the disagree count —
    //         if it's small and nonzero, inspect a few: near-tie logits?
    assert(!"TODO: write test_agreement_with_pytorch");
}

static void test_accuracy_matches_baseline() {
    // Arrange: same loads (THINK: loading twice is wasteful — restructure
    //          so both tests share one loaded dataset. How?)
    // Act: accuracy vs TRUE labels.
    // Assert: within 0.005 of PYTHON_BASELINE.
    assert(!"TODO: write test_accuracy_matches_baseline");
}

int main() {
    test_agreement_with_pytorch();   std::printf("agreement w/ pytorch ok\n");
    test_accuracy_matches_baseline();std::printf("accuracy vs baseline ok\n");
    std::printf("test_validation: ALL PASSED — the project is now real.\n");
    return 0;
}