// Phase 4 benchmark harness.
//
// Build + run from the repo root:
//   make bench
//
// Reports inference throughput over the full test set AND the PyTorch
// agreement count, so a build that got faster by breaking the math is
// impossible to miss.
//
// WHY THIS REPLACED THE OLD SMOKE TEST: main.cpp used to forward a 784x1 of
// zeros and assert the output shape was 10x1. That proved the loader and the
// shape plumbing worked, and nothing else — zeros are not a digit, so there
// was no right answer to compare against. tests/test_validation.cpp covers
// correctness properly now, which frees this file up to answer the Phase 4
// question instead: how fast is it, and did it stay correct?
//
// ============================ STUDY BANK =============================
// The measurement rules matter as much as the code. Get these wrong and every
// number you report afterwards is noise:
//
//   1. LOAD OUTSIDE THE TIMER. Reading weights.bin and the 31 MB
//      test_cases.bin is disk + parse work, not inference. Time them
//      separately if you're curious, but never inside the number you quote.
//   2. WARM UP FIRST. Run some samples and throw the result away before
//      timing. The first pass pays for page faults and cold caches. THINK:
//      my two back-to-back -O2 runs measured 23.1k and 24.2k img/s on
//      identical code. Which one is "the" number, and why is that question
//      the wrong shape?
//   3. REPEAT AND TAKE THE MEDIAN, not the mean — one scheduler hiccup
//      poisons a mean, and you care about typical throughput.
//   4. DON'T LET THE OPTIMIZER DELETE YOUR WORK. If nothing observable
//      depends on the predictions, a good compiler at -O2 is entitled to
//      notice that and remove the loop. Counting agreement fixes this for
//      free: the count gets printed, so the work must happen.
//   5. std::chrono::steady_clock, not system_clock — steady_clock cannot jump
//      backwards when the OS adjusts the wall clock.
//
// WHAT TO REPORT: images/sec, ms/image, agreement count, and the flags the
// binary was built with. A throughput number without its build flags is
// unfalsifiable — recall the 20x gap between -O0 and -O2 on this exact code.
// =====================================================================

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "matrix.h"
#include "network.h"
#include "weightloader.h"

// TODO(you): DECISION FIRST — `Sample` and the test_cases.bin reader already
// exist in tests/test_validation.cpp. You need both here. Copy-pasting them
// gives you two readers of the same file format that can drift apart, which is
// exactly the landmine the format contract was meant to kill.
//   Option A: hoist both into a header (src/testcases.h?) and include it from
//             this file and from tests/test_validation.cpp.
//   Option B: duplicate, and accept the drift risk.
// Pick one deliberately and write down why.

// TODO(you): 784 floats -> a 784x1 Matrix. You already wrote this loop twice
// in test_validation.cpp. THINK: that's the third copy — same argument as
// above. Where should it actually live?
// static Matrix pixels_to_column(const std::vector<float>& pixels);

struct BenchResult {
    double   images_per_sec;
    double   ms_per_image;
    std::size_t agreement;   // how many matched PyTorch's argmax
    std::size_t total;
};

// One timed sweep over every sample. No allocation of the dataset, no loading,
// no printing — just predict, compare, and time.
// TODO(you)
static BenchResult run_pass(network& net, const std::vector<Sample>& samples);

int main(int argc, char** argv) {
    // TODO(you): optional CLI args, with sane defaults so `make bench` needs none.
    //   argv[1] -> weights path   (default "data/weights.bin")
    //   argv[2] -> test cases path(default "data/test_cases.bin")
    //   argv[3] -> repeat count   (default 5)
    // THINK: main.cpp's old gotcha still applies — these are relative paths,
    // so this must be run from the repo root.

    // TODO(you): load the network and the samples. OUTSIDE the timer.
    //   Print how long loading took, clearly labelled as load time, so nobody
    //   confuses it with inference time.

    // TODO(you): one warmup pass. Discard the BenchResult.

    // TODO(you): run `repeats` timed passes, collect the images_per_sec of each.

    // TODO(you): assert every pass reported the SAME agreement count. If two
    // passes over identical data disagree, you have nondeterminism (usually
    // uninitialised memory) and the throughput number is meaningless.

    // TODO(you): report median images_per_sec, ms/image, agreement/total, and
    // the sample count. Consider printing every pass too — the spread tells
    // you how much to trust the median.

    (void)argc;
    (void)argv;
    return 0;
}
