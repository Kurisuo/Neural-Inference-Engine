#include <cassert>
#include <cmath>
#include <cstdio>

#include "matrix.h"

static bool approx(float a, float b, float eps = 1e-6f) {
    return std::fabs(a - b) < eps;
}

static void test_construction() {

    Matrix matrix(5, 5);
    assert(matrix.getCols() == 5 && matrix.getRows() == 5);
    for(std::size_t i = 0; i < matrix.getRows(); i++){
        for(std::size_t j = 0; j < matrix.getCols(); j ++){
            assert(approx(matrix.at(i, j), 0.0f));
        }
    }
}

static void test_element_access() {

    Matrix matrix(2, 2);
    
    //check dimensions
    assert(matrix.getCols() == 2 && matrix.getRows() == 2);

    //write to matrix
    matrix.at(0, 0) = 1.0f;
    matrix.at(0, 1) = 2.0f;
    matrix.at(1, 0) = 3.0f;
    matrix.at(1, 1) = 4.0f;

    const Matrix& constMatrix = matrix;
    assert(approx(constMatrix.at(0, 0), 1.0f));
    assert(approx(constMatrix.at(0, 1), 2.0f));
    assert(approx(constMatrix.at(1, 0), 3.0f));
    assert(approx(constMatrix.at(1, 1), 4.0f));
}

static void test_multiply_hand_computed() {
    // Paper first: [[1,2,3],[4,5,6]] · [[1],[0],[2]] → ?
    // Assert shape and both elements via approx()

    Matrix matrix(2, 3);
    Matrix otherMatrix(3, 1);

    matrix.at(0, 0) = 1.0f;
    matrix.at(0, 1) = 2.0f;
    matrix.at(0, 2) = 3.0f;
    matrix.at(1, 0) = 4.0f;
    matrix.at(1, 1) = 5.0f;
    matrix.at(1, 2) = 6.0f;

    otherMatrix.at(0, 0) = 7.0f;
    otherMatrix.at(1, 0) = 8.0f;
    otherMatrix.at(2, 0) = 9.0f;

    Matrix result = matrix.multiply(otherMatrix);
    assert(result.getCols() == 1 && result.getRows() == 2);
    assert(approx(result.at(0, 0), 50.0f));
    assert(approx(result.at(1, 0), 122.0f));
}

static void test_multiply_by_identity() {
    // Arrange: small A, identity I of matching size
    // Assert: I.multiply(A) matches A element-wise

    Matrix identity(2, 2);
    identity.at(0, 0) = 1.0f;
    identity.at(0, 1) = 0.0f;
    identity.at(1, 0) = 0.0f;
    identity.at(1, 1) = 1.0f;

    Matrix A(2, 2);
    A.at(0, 0) = 10.0f;
    A.at(0, 1) = 20.0f;
    A.at(1, 0) = 30.0f;
    A.at(1, 1) = 40.0f;

    Matrix result = identity.multiply(A);
    
    assert(approx(A.at(0, 0), result.at(0, 0)));
    assert(approx(A.at(0, 1), result.at(0, 1)));
    assert(approx(A.at(1, 0), result.at(1, 0)));
    assert(approx(A.at(1, 1), result.at(1, 1)));
}

static void test_add() {

    Matrix matrixA(2, 2);
    Matrix matrixB(2, 2);

    matrixA.at(0, 0) = 1.0f;
    matrixA.at(0, 1) = 2.0f;
    matrixA.at(1, 0) = 3.0f;
    matrixA.at(1, 1) = 4.0f;

    matrixB.at(0, 0) = 5.0f;
    matrixB.at(0, 1) = 6.0f;
    matrixB.at(1, 0) = 7.0f;
    matrixB.at(1, 1) = 8.0f;

    Matrix result = matrixA.add(matrixB);

    assert(approx(result.at(0, 0), 6.0f));
    assert(approx(result.at(0, 1), 8.0f));
    assert(approx(result.at(1, 0), 10.0f));
    assert(approx(result.at(1, 1), 12.0f));
}

static void test_transpose() {
    // Arrange: 2×3; Act: transpose
    // Assert: shape 3×2; a corner element actually traveled
    Matrix matrix(2, 3);
    matrix.at(0, 0) = 1.0f;
    matrix.at(0, 1) = 2.0f;
    matrix.at(0, 2) = 3.0f;
    matrix.at(1, 0) = 4.0f;
    matrix.at(1, 1) = 5.0f;
    matrix.at(1, 2) = 6.0f;

    Matrix transposed = matrix.transpose();
    assert(transposed.getCols() == 2 && transposed.getRows() == 3);
    assert(approx(transposed.at(2, 1), matrix.at(1, 2)));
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
