#include "Matrix.h"
#include <cassert>

/* ==================== REQUIREMENTS — matrix.cpp (Phase 1) ====================
 * Behavioral requirements per operation. Implement in this order; re-run
 * tests/test_matrix after each.
 *
 * CONSTRUCTION
 *   - We require a rows x cols buffer of zeros to exist the instant the object
 *     does. (Look up: std::vector's fill constructor; member initializer list —
 *     use the list, not assignments in the body.)
 *

 *
 * MULTIPLY (the inner loop of the whole engine)
 *   - We require the inner-dimension rule enforced loudly: left cols == right rows.
 *   - We require the result shaped (left rows x right cols).
 *   - PAPER FIRST: compute [[1,2,3],[4,5,6]] · [[1],[0],[2]] by hand. That
 *     worked example becomes your first multiply unit test.
 *   - Three nested loops. Decide what i, j, k each iterate over BEFORE typing —
 *     which one is the "sum over" index?
 *   - Accumulate each output element in a local float; store it once.
 *     (Why might that matter? Phase 4 measures exactly this.)
 *
 * ADD
 *   - We require both dimensions to match exactly, enforced loudly.
 *   - THINK: loop 2-D through your accessor, or 1-D straight over the flat
 *     storage — one of the two is both simpler AND faster. Which, and why?
 *
 * TRANSPOSE
 *   - We require element (i, j) of the source to land at... draw a 2x3 on
 *     paper and move ONE element to convince yourself which way it goes.
 * ============================================================================= */


Matrix::Matrix(std::size_t rows, std::size_t cols) : rows_(rows), cols_(cols), data_(rows * cols, 0.0f) {}
std::vector<float> buff(rows_ * cols_, 0);

//Read & Write
float& Matrix::at(std::size_t i, std::size_t j) {
    assert(i < rows_ && j < cols_);
    return data_[i * cols_ + j];
}

//Read-Only
const float& Matrix::at(std::size_t i, std::size_t j) const {
    assert(i < rows_ && j < cols_);
    return data_[i * cols_ + j];
}

Matrix Matrix::add(const Matrix& other) const {
    //Of equal dimension
    assert(rows_ == other.rows_ && cols_ == other.cols_);
    Matrix result(rows_, cols_);

    for(std::size_t iter = 0; iter < rows_; iter++){
        result.data_[iter] = this->data_[iter] + other.data_[iter]; 
    }

    return result;
}


