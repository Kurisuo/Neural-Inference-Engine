#include "matrix.h"
#include <cassert>

Matrix::Matrix(std::size_t rows, std::size_t cols) : rows_(rows), cols_(cols), data_(rows * cols, 0.0f) {}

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

//Arithmetic Operations

Matrix Matrix::add(const Matrix& other) const {
    //Of equal dimension
    assert(rows_ == other.rows_ && cols_ == other.cols_);
    Matrix result(rows_, cols_);

    for(std::size_t iter = 0; iter < rows_ * cols_; iter++){
        result.data_[iter] = this->data_[iter] + other.data_[iter]; 
    }

    return result;
}

Matrix Matrix::multiply(const Matrix& other) const { 
    assert(cols_ == other.rows_);
    Matrix result(rows_, other.cols_);

    //Iterate over rows of Matrix A
    for(std::size_t x = 0; x < rows_; x++){

        //Iteratre over cols of Matrix B
        for(std::size_t y = 0; y < other.cols_; y++){
        
            //Iterate over rows of Matrix B
            for(std::size_t z = 0; z < other.rows_; z++) {
               result.at(x, y) += this->at(x, z) * other.at(z, y);
            }
        }
    }

    return result;
}

Matrix Matrix::transpose() const { 

    Matrix result(cols_, rows_);    

    for(std::size_t i = 0; i < result.rows_; i++){ 
        for(std::size_t j = 0; j < result.cols_; j++){
            result.at(i,j) = this->at(j, i);
        }
    }

    return result;
}

//getters

std::size_t Matrix::getCols() const {
    return this->cols_;
}

std::size_t Matrix::getRows() const {
    return this->rows_;
}

float* Matrix::getData() { 
    return data_.data();
}

const float* Matrix::getData() const {
    return data_.data();
}

