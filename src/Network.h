#ifndef NETWORK_H
#define NETWORK_H

#include <vector>

#include "layer.h"
#include "matrix.h"

/* ============================== STUDY BANK ==============================
 * PHASE 2 (easiest class — the network is literally a list of layers).
 *
 * Concepts:
 *   - std::vector<Layer> and range-based for loops.
 *   - Chaining: output of layer k is the input of layer k+1. THINK: one
 *     loop, one Matrix variable that keeps getting replaced.
 *   - forward() returns the LOGITS (10x1 Matrix); predict() returns the
 *     digit (int) via argmax. Keep BOTH public:
 *       * test_validation.cpp compares logits against PyTorch's,
 *       * main.cpp / the demo wants the digit.
 *
 * Who decides apply_relu? Not this class. Layers 1 and 2: true.
 * Layer 3: FALSE (raw logits). That knowledge belongs to whoever
 * assembles the Network — i.e., the weight loader.
 * ======================================================================= */
class Network {
public:
    void add_layer(Layer layer);

    Matrix forward(const Matrix& input) const;
    int    predict(const Matrix& input) const;

private:
    std::vector<Layer> layers_;
};

#endif // NETWORK_H