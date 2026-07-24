#ifndef NETWORK_H
#define NETWORK_H

#include <vector>

#include "layer.h"
#include "matrix.h"
/* ===================== REQUIREMENTS — network.h (Phase 2) =====================
 * Easiest unit — a network is literally an ordered list of layers.
 *
 * WHAT A NETWORK IS
 *   - We require an ordered collection of Layers and a way to append one.
 *
 * WHAT A NETWORK DOES — two public operations, and BOTH must stay public:
 *   - Forward: run the input through every layer in order and return the
 *     final LOGITS (a 10x1 Matrix for this project).
 *     (tests/test_validation.cpp compares these against PyTorch's.)
 *   - Predict: the winning digit (an int), i.e. argmax of forward's output.
 *     (main.cpp and the demo want this.)
 *
 * WHO DECIDES THE RELU FLAGS
 *   - Not this class. Layers 1 and 2: on. Layer 3: OFF (raw logits out).
 *     That knowledge belongs to whoever assembles the network — the weight
 *     loader. This class just runs whatever it was given.
 *
 * STUDY
 *   - std::vector of your Layer type; range-based for loops;
 *     push_back vs emplace_back (look up the difference — either works).
 * ============================================================================== */

    class network {

        public: 

            //output matrix attained after running forward pass x amount of times
            int predictDigit(const Matrix& columnVector);
            void addLayer(const layer& newLayer);
            Matrix forward(const Matrix& columnVector);

        private: 

            std::vector<layer> layerList_;


    };

#endif // NETWORK_H