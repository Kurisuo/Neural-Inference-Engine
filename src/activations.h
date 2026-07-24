#ifndef ACTIVATIONS_H
#define ACTIVATIONS_H

#include "matrix.h"
#include <cassert>
#include <algorithm>

    //Mutating in-place
    inline void ReLU(Matrix& matrix) { 
        for(std::size_t iter = 0; iter < matrix.getCols() * matrix.getRows(); iter++){
            matrix.getData()[iter] = std::max(0.0f, matrix.getData()[iter]);
        }
    }

    inline std::size_t ARGMAX(const Matrix& columnVector){
        assert(columnVector.getCols() == 1 && columnVector.getRows() > 0);

        float bestValue = columnVector.getData()[0]; 
        std::size_t bestIndex = 0;
        
        for(std::size_t locate = 1; locate < columnVector.getRows(); locate++){
            if(columnVector.getData()[locate] > bestValue){
                bestIndex = locate;
                bestValue = columnVector.getData()[locate];
           }
        }
        return bestIndex; 
    }

#endif // ACTIVATIONS_H