#include "matrix.h"

#include <cassert>

/* Placeholder bodies below exist ONLY so the skeleton compiles on day one.
 * Every `return Matrix(0, 0);` and `(void)x;` is yours to delete. */

/* THINK (constructor):
 * - Member initializer list, not assignments in the body.
 * - data_ must end up with rows*cols zeros. One vector constructor does it. */
Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols) /* TODO(you): initialize data_ here too */ {
}

std::size_t Matrix::rows() const {
    return rows_;
}

std::size_t Matrix::cols() const {
    return cols_;
}

/* THINK (at, both overloads):
 * - assert(i < rows_ && j < cols_) — catch bad indices NOW, not as a
 *   silent wrong answer three layers deep.
 * - Both overloads use the exact same flat-index formula.               */
float& Matrix::at(std::size_t i, std::size_t j) {
    // TODO(you)
    (void)i; (void)j;
    return data_[0]; // placeholder — WRONG, replace
}

const float& Matrix::at(std::size_t i, std::size_t j) const {
    // TODO(you)
    (void)i; (void)j;
    return data_[0]; // placeholder — WRONG, replace
}

/* THINK (multiply) — the inner loop of the whole engine:
 * - Dimension rule: this->cols_ must equal other.rows_. assert it.
 * - Result shape: rows_ x other.cols_.
 * - PAPER FIRST: compute [[1,2,3],[4,5,6]] * [[1],[0],[2]] by hand.
 *   That worked example becomes your first unit test.
 * - Three nested loops. Decide what i, j, k each iterate over BEFORE
 *   typing. Which one is the "sum over" index?
 * - Accumulate into a local float; write to the result once per element.
 *   (Why might that matter? You'll measure exactly this in Phase 4.)    */
Matrix Matrix::multiply(const Matrix& other) const {
    // TODO(you): implement from memory, then check against the paper calc.
    (void)other;
    return Matrix(0, 0); // placeholder
}

/* THINK (add):
 * - assert both dimensions match.
 * - You can loop 2-D with at(), or 1-D straight over data_ — one of the
 *   two is simpler AND faster. Which, and why?                          */
Matrix Matrix::add(const Matrix& other) const {
    // TODO(you)
    (void)other;
    return Matrix(0, 0); // placeholder
}

/* THINK (transpose):
 * - result.at(j, i) = this->at(i, j) ... or is it the other way? Draw a
 *   2x3 on paper and move one element to convince yourself.             */
Matrix Matrix::transpose() const {
    // TODO(you)
    return Matrix(0, 0); // placeholder
}