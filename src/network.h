#ifndef NETWORK_H
#define NETWORK_H

#include <vector>

#include "layer.h"
#include "matrix.h"


    class network {

        public: 

            //output matrix attained after running forward pass x amount of times
            std::size_t predictDigit(const Matrix& columnVector);
            void addLayer(const layer& newLayer);
            Matrix forward(const Matrix& columnVector);

        private: 

            std::vector<layer> layerList_;


    };

#endif // NETWORK_H