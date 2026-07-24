#include "layer.h"
#include "activations.h"
#include <cassert>
#include <utility>

/* ===================== REQUIREMENTS — layer.cpp (Phase 2) =====================
 * CONSTRUCTION
 *   - We require members initialized via the initializer list. (If you studied
 *     std::move, this is where it earns its keep.)
 *   - We require the bias-shape check (output-dim x 1) to live here.
 *
 * FORWARD
 *   - We require the input shape validated first, loudly.
 *   - We require the order: multiply, then add, then (maybe) activate.
 *   - We require this to be roughly three calls into code you already built
 *     (Matrix + activations). If it's longer than that, something leaked in
 *     that belongs elsewhere.
 *   - Whether ReLU mutates or copies depends on the API you chose in
 *     activations.h — this is where that decision bites. Be consistent with it.
 * ============================================================================== */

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
    assert(input.getCols() == 1 && input.getRows() > 0 && input.getRows() == weights_.getRows());

    Matrix nonBiasMatrix = weights_.multiply(input);
    Matrix addedBiasMatrix = nonBiasMatrix.add(bias_);
   
    if(use_relu_){
        ReLU(addedBiasMatrix);
    }


 return addedBiasMatrix;
}




