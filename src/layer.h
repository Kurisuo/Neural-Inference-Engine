#ifndef LAYER_H
#define LAYER_H

#include "matrix.h"

class layer { 

    public: 

    layer(Matrix weightMatrix, Matrix biasVector, bool activateRELU); //Only pass in these three, we access the rows_ and cols_ dimensions from the weights matrix

    Matrix forward(const Matrix& input); //Input matrix goes in here


    private:
        Matrix weights_;
        Matrix bias_;
        bool use_relu_;

};


#endif