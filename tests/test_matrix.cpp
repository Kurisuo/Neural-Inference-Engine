#include <cassert>
#include <cstdio>

#include "matrix.h"

/* ============================== STUDY BANK ==============================
 * PHASE 1 unit test. Framework-free: assert() + main() that prints a
 * line per test and a final ALL PASSED. Write each test RED, then green.
 *
 * LOCKED CONTRACTS (see PROJECT_CONTEXT_1.md § Phase 1):
 *   - flat std::vector<float>, row-major; index = i * cols + j
 *   - column vector = n × 1 Matrix (no separate Vector type)
 *
 * WHAT TO TEST:
 *   1. Construction — dimensions correct, all elements zero
 *   2. Element access — write cells, read them back
 *   3. Multiply, hand-computed — [[1,2,3],[4,5,6]] · [[1],[0],[2]]
 *      (solve on paper FIRST, then assert)
 *   4. Multiply by identity — I·A == A
 *   5. Add — one small same-shape case
 *   6. Transpose — 2×3 → 3×2; spot-check a corner element moved
 *
 * REQUIRED: float-comparison helper (|a-b| < eps). Never assert exact
 * equality on computed floats. Dimension-mismatch asserts abort — skip
 * testing those without a framework.
 * ======================================================================= */

// TODO(you): implement approx — used by every float assert below.
static bool approx(float a, float b, float eps = 1e-6f) {
    (void)a; (void)b; (void)eps;
    return false; // placeholder — replace
}

static void test_construction() {
    // Arrange/Act: Matrix(rows, cols)
    // Assert: getRows/getCols match; every at(i,j) is 0
    assert(!"TODO: write test_construction");
}

static void test_element_access() {
    // Arrange: Matrix; write a few cells via at()
    // Assert: read-back matches; const overload usable on const Matrix&
    assert(!"TODO: write test_element_access");
}

static void test_multiply_hand_computed() {
    // Paper first: [[1,2,3],[4,5,6]] · [[1],[0],[2]] → ?
    // Assert shape and both elements via approx()
    assert(!"TODO: write test_multiply_hand_computed");
}

static void test_multiply_by_identity() {
    // Arrange: small A, identity I of matching size
    // Assert: I.multiply(A) matches A element-wise
    assert(!"TODO: write test_multiply_by_identity");
}

static void test_add() {
    // Arrange: two same-shape matrices
    // Assert: element-wise sum (paper values)
    assert(!"TODO: write test_add");
}

static void test_transpose() {
    // Arrange: 2×3; Act: transpose
    // Assert: shape 3×2; a corner element actually traveled
    assert(!"TODO: write test_transpose");
}

int main() {
    test_construction();           std::printf("construction        ok\n");
    test_element_access();         std::printf("element access      ok\n");
    test_multiply_hand_computed(); std::printf("multiply (paper)    ok\n");
    test_multiply_by_identity();   std::printf("multiply identity   ok\n");
    test_add();                    std::printf("add                 ok\n");
    test_transpose();              std::printf("transpose           ok\n");
    std::printf("test_matrix: ALL PASSED\n");
    return 0;
}
