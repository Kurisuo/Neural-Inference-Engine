#include <cassert>
#include <cstdio>
#include <cmath>

#include "activations.h"
#include "layer.h"
#include "matrix.h"
#include "network.h"

/* ============================== STUDY BANK ==============================

 * The idea: real weights are 100k+ inscrutable floats. So you prove the
 * MACHINERY on a network small enough to run entirely on paper. If a
 * 2-neuron network does exactly what your pencil says, the only thing the
 * 784-neuron network adds is scale.
 *
 * THE RULE FOR THIS FILE: every expected value is computed BY HAND before
 * you write the assert. The arithmetic is the exercise. Keep the paper.
 *
 * Concepts:
 *   - Building Matrix values by hand: construct, then at(i,j) = value.
 *     THINK: a helper like `Matrix make_vec2(float a, float b)` will save
 *     you a lot of typing here. Writing tiny test helpers is a skill.
 *   - Composition testing: Layer alone first, then two chained, then
 *     Network::predict end to end. Each test adds ONE new moving part —
 *     when something fails you know exactly which part it was.
 *
 * WHAT TO TEST:
 *   1. single layer, relu ON — suggested setup (answer is yours to derive):
 *          W = [[1, 0],
 *               [0,-1]]      b = [0, 1]^T      x = [2, 3]^T
 *      Work z = W·x + b on paper, then apply ReLU. Note the setup is
 *      chosen so ReLU actually has something to clip — check your paper
 *      answer has a zero in it. Assert both elements via approx().
 *   2. single layer, relu OFF — SAME W, b, x as test 1. The negative
 *      value must survive. This catches the classic wiring bug where
 *      forward() applies ReLU unconditionally and ignores the flag.
 *      (Layer 3 of the real network depends on this behaving.)
 *   3. two layers chained — feed test 1's output into a second 2x2 layer
 *      you pick yourself. THINK about shapes: what must layer 2's W.cols()
 *      equal? Paper first, then assert the final vector.
 *   4. predict() end to end — one no-relu layer whose W and b you rig so
 *      a KNOWN index wins, with every logit negative except your winner…
 *      or all negative including the winner. THINK: why is the all-
 *      negative version the stronger test? (test_activations.cpp knows.)
 * ======================================================================= */

// TODO(you): same approx() helper as test_matrix.cpp.
// THINK: two test files both want it — copy it for now, and file away
// "shared test utils header" as a cleanup for later. Copying twice is
// fine; three times means extract.
static bool approx(float a, float b, float eps = 1e-6f) {
    return std::fabs(a - b) < eps;
}

static void test_layer_forward_relu_on() {
    // Arrange: W, b, x from the study bank. Your paper answer in hand.
    // Act: Layer(...).forward(x)
    // Assert: shape is 2x1, both elements match the paper via approx().

    Matrix weight(2, 2);
    weight.at(0, 0) = 1;
    weight.at(0, 1) = 0;
    weight.at(1, 0) = 0;
    weight.at(1, 1) = -1;

    Matrix bias(2, 1);
    bias.at(0, 0) = 0;
    bias.at(1, 0) = 1;
    
    Matrix input_(2, 1);
    input_.at(0, 0) = 2;
    input_.at(1, 0) = 3;

    layer layer_(weight, bias, true);
    Matrix output = layer_.forward(input_);


    assert(!"TODO: write test_layer_forward_relu_on");
}

static void test_layer_forward_relu_off() {
    assert(!"TODO: write test_layer_forward_relu_off");
}

static void test_two_layer_chain() {
    assert(!"TODO: write test_two_layer_chain");
}

static void test_predict_end_to_end() {
    assert(!"TODO: write test_predict_end_to_end");
}

int main() {
    test_layer_forward_relu_on();  std::printf("layer relu-on   ok\n");
    test_layer_forward_relu_off(); std::printf("layer relu-off  ok\n");
    test_two_layer_chain();        std::printf("two-layer chain ok\n");
    test_predict_end_to_end();     std::printf("predict e2e     ok\n");
    std::printf("test_network: ALL PASSED\n");
    return 0;
}