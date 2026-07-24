#include <cassert>
#include <cstdio>

#include "activations.h"
#include "matrix.h"

/* ============================== STUDY BANK ==============================
 * PHASE 2 — activations only. Same framework-free pattern as
 * test_matrix.cpp. Prove ReLU and argmax BEFORE Layer/Network tests
 * lean on them.
 *
 * WHAT TO TEST:
 *   1. ReLU — mixed positive / negative / zero; negatives become 0;
 *      positives unchanged. Match YOUR API (in-place mutate vs copy).
 *   2. argmax — clear winner in a column vector; returns that index.
 *   3. argmax all-negative trap — EVERY value < 0, including the winner.
 *      Init-from-0.0f fails here; init-from-first-element passes.
 *      (This is why Network's last layer keeps raw logits.)
 *   4. argmax ties — first occurrence wins (matches PyTorch).
 *
 * Skip testing the "non-column assert aborts" path without a framework.
 * ======================================================================= */

// TODO(you): same approx() idea as test_matrix if you assert float values.
static bool approx(float a, float b, float eps = 1e-6f) {
    (void)a; (void)b; (void)eps;
    return false; // placeholder — replace
}

static void test_relu_mixed() {
    // Arrange: column (or small matrix) with +, −, 0
    // Act: ReLU(...)
    // Assert: negatives clipped; others unchanged (via approx)
    assert(!"TODO: write test_relu_mixed");
}

static void test_argmax_clear_winner() {
    // Arrange: n×1 with an obvious max
    // Assert: ARGMAX returns that index
    assert(!"TODO: write test_argmax_clear_winner");
}

static void test_argmax_all_negative() {
    // Arrange: every logit < 0; one is least-negative (the winner)
    // Assert: that index — NOT "wrong because init was 0.0f"
    assert(!"TODO: write test_argmax_all_negative");
}

static void test_argmax_ties_first_wins() {
    // Arrange: two equal maxima
    // Assert: smaller index (first occurrence)
    assert(!"TODO: write test_argmax_ties_first_wins");
}

int main() {
    test_relu_mixed();             std::printf("relu mixed          ok\n");
    test_argmax_clear_winner();    std::printf("argmax clear        ok\n");
    test_argmax_all_negative();    std::printf("argmax all-neg      ok\n");
    test_argmax_ties_first_wins(); std::printf("argmax ties         ok\n");
    std::printf("test_activations: ALL PASSED\n");
    return 0;
}
