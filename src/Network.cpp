#include "network.h"

#include "activations.h"
#include <cassert>

 void network::addLayer(const layer& newLayer) {
    layerList_.push_back(newLayer);
 }

//Loop through layers
 Matrix network::forward(const Matrix& inputVector) {
    assert(!layerList_.empty());
    Matrix output = inputVector; 

    for(auto& x : layerList_){
        output = x.forward(output);
    }

    return output;
 }

 std::size_t network::predictDigit(const Matrix& inputVector){

    std::size_t digit = ARGMAX(forward(inputVector));

    return digit;
 }

