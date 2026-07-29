#include <cassert>
#include <cstdio>
#include <cmath>

#include "activations.h"
#include "matrix.h"

static bool approx(float a, float b, float eps = 1e-6f) {
    return fabs(a - b) < eps;
}

//testing relu in-place
static void test_relu_mixed() {

    Matrix testMatrix(2, 2);
    testMatrix.at(0, 0) = -1;
    testMatrix.at(0, 1) = 1;
    testMatrix.at(1, 0) = 0;
    testMatrix.at(1, 1) = - 5;

    ReLU(testMatrix);
    //assert positives
    assert(approx(testMatrix.at(0, 1), 1.0f));
    //assert negatives
    assert(approx(testMatrix.at(0, 0), 0.0f));
    assert(approx(testMatrix.at(1, 1), 0.0f));
    //assert zeroes
    assert(approx(testMatrix.at(1, 0), 0.0f));
}

static void test_argmax_clear_winner() {

    Matrix output(4, 1);
    output.at(0, 0) = 1;
    output.at(1, 0) = 2;
    output.at(2, 0) = 5;
    output.at(3, 0) = 9999;

    assert(ARGMAX(output) == 3);
}

static void test_argmax_all_negative() {
   
    Matrix output(4, 1);
    output.at(0, 0) = -1;
    output.at(1, 0) = -7777;
    output.at(2, 0) = -8888;
    output.at(3, 0) = -9999;
 
    assert(ARGMAX(output) == 0);
}

static void test_argmax_ties_first_wins() {

    Matrix output(4, 1);
    output.at(0, 0) = 1;
    output.at(1, 0) = 1;
    output.at(2, 0) = 9999;
    output.at(3, 0) = 9999;

    assert(ARGMAX(output) == 2);
}

int main() {

    test_relu_mixed();             std::printf("relu mixed          ok\n");
    test_argmax_clear_winner();    std::printf("argmax clear        ok\n");
    test_argmax_all_negative();    std::printf("argmax all-neg      ok\n");
    test_argmax_ties_first_wins(); std::printf("argmax ties         ok\n");
    std::printf("test_activations: ALL PASSED\n");
    return 0;

}