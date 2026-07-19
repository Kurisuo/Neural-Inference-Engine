#ifndef MATRIX_H
#define MATRIX_H

#include <cstddef>
#include <vector>


/* ======================= REQUIREMENTS — matrix.h (Phase 1) =======================

 *   - Storage is ONE contiguous flat buffer of float, ROW-MAJOR.
 
 *   - A column vector is just an n x 1 Matrix. No separate Vector type.
 *

 *   - Construct from a row count and column count, every element starting at zero.
 *   
 * 
 *   - Matrix product: (m x n) times (n x p) gives (m x p). Mismatched inner
 *     dimensions must fail LOUDLY, never silently compute garbage.
 * 
 *   - Element-wise sum of two matrices of exactly the same shape.
 * 
 *   - Transpose.
 * 
 *   - Access to the raw contiguous storage — binary file IO needs a byte target.
 *
 * DESIGN DECISIONS THAT ARE YOURS (make them consciously; write a one-line
 * comment in this file recording each choice):
 * 
 *   - Do operations return a new Matrix, or mutate in place? (Recommended:
 *     return new — simple beats fast until Phase 4. Whatever you pick,
 *     stay consistent; Layer and Network will be written against it.)
 * 


 * =============================================================================== */

class Matrix {



    public:

        Matrix(std::size_t rows, std::size_t cols);

        float& at(std::size_t i, std::size_t j);
        const float& at(std::size_t, std::size_t j) const;        
        Matrix Matrix::add(const Matrix& other) const;

    private:

        std::vector<float> data_;
        int cols_;
        int rows_;
};



#endif // MATRIX_H