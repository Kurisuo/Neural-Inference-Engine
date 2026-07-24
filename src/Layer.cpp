#include "layer.h"
#include "activations.h"
#include <cassert>
#include <utility>

//std::move to prevent copying massive information
layer::layer(Matrix weightMatrix, Matrix biasVector, bool activateRELU) :
 
 weights_(std::move(weightMatrix)), 
 bias_(std::move(biasVector)), 
 use_relu_(activateRELU) 

{
    assert(bias_.getRows() == weights_.getRows() && bias_.getCols() == 1);
}


Matrix layer::forward(const Matrix& input) {
    // z = W * x + b
    //Check Column Vector, Check existing rows, Check height of matrixes
    assert(input.getCols() == 1 && input.getRows() > 0 && input.getRows() == weights_.getCols());

    Matrix nonBiasMatrix = weights_.multiply(input);
    Matrix addedBiasMatrix = nonBiasMatrix.add(bias_);
   
    if(use_relu_){
        ReLU(addedBiasMatrix);
    }


 return addedBiasMatrix;
}




