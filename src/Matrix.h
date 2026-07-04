#ifndef MATRIX_H
#define MATRIX_H

#include <cstddef>
#include <vector>

/* ============================== STUDY BANK ==============================
 * PHASE 1. Hardest and most important file — everything sits on this.
 * Build it first, hand-test it on tiny matrices before touching Layer.
 *
 * Concepts to study before implementing:
 *   - Row-major order. ONE formula runs this entire class:
 *         flat_index(i, j) = i * cols + j
 *     Derive it on paper for a 2x3 matrix before writing any code.
 *   - std::vector<float> as owned storage. Look up: RAII, "rule of zero"
 *     (why this class needs no destructor / copy ctor / delete).
 *   - const correctness: which methods promise not to modify *this?
 *     Look up: "const member functions".
 *   - const overloading of element access — why you need BOTH:
 *         float&       at(i, j);
 *         const float& at(i, j) const;
 *     (Hint: multiply() is const and still has to READ elements.)
 *   - assert() from <cassert> for bounds + dimension checks. Loud in
 *     debug builds, compiled out with -DNDEBUG.
 *   - Pass-by-const-reference: why `multiply(const Matrix& other)` and
 *     not `multiply(Matrix other)`. Look up: cost of copying big objects.
 *
 * Design decisions already made (the rest of the project assumes these):
 *   - A column vector is just a Matrix with cols == 1. The input image is
 *     a 784x1 Matrix. One class; no separate Vector type.
 *   - multiply / add / transpose RETURN A NEW Matrix. Simple beats fast
 *     for now — Phase 4 is where speed happens.
 * ======================================================================= */
class Matrix {
public:
    // Construct a rows x cols matrix, all elements zero.
    // THINK: std::vector has a constructor that does the fill in one line.
    Matrix(std::size_t rows, std::size_t cols);

    std::size_t rows() const;
    std::size_t cols() const;

    // Element access (read/write and read-only overloads).
    // THINK: assert bounds, then apply THE formula.
    float&       at(std::size_t i, std::size_t j);
    const float& at(std::size_t i, std::size_t j) const;

    // Matrix product: (m x n) * (n x p) -> (m x p).
    // In this project p is almost always 1 (matrix times column vector).
    Matrix multiply(const Matrix& other) const;

    // Element-wise sum. Shapes must match exactly.
    Matrix add(const Matrix& other) const;

    // (m x n) -> (n x m). You need this for real only if your export kept
    // the .T layout — build it regardless; it's a good indexing exercise
    // and test_matrix.cpp exercises it.
    Matrix transpose() const;

private:
    std::size_t rows_;
    std::size_t cols_;
    std::vector<float> data_;   // flat, row-major, size == rows_ * cols_
};

#endif // MATRIX_H