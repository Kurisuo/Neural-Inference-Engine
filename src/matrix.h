#ifndef MATRIX_H
#define MATRIX_H

#include <cstddef>
#include <vector>

class Matrix {

    public:

        Matrix(std::size_t rows, std::size_t cols);

        float& at(std::size_t i, std::size_t j);
        const float& at(std::size_t, std::size_t j) const;        

        //Arithmatic   
        Matrix add(const Matrix& other) const;
        Matrix transpose() const;
        Matrix multiply(const Matrix& other) const;

        //Getter Functions

        std::size_t getCols() const;
        std::size_t getRows() const;

        float* getData();
        const float* getData() const;


    private:
        std::size_t rows_;
        std::size_t cols_;
        std::vector<float> data_;

    };



#endif 