/* ====================== REQUIREMENTS — layer.h (Phase 2) ======================
 * The math this unit exists for (this IS the engine, §2 of your notes):
 *      z = W · x + b        then        a = ReLU(z)   [only if flagged]
 * Shapes, layer 1:  (128x784)·(784x1) + (128x1) -> (128x1)
 *
 * WHAT A LAYER IS
 *   - We require a Layer to own exactly three things: its weight matrix, its
 *     bias vector, and an on/off choice for ReLU. Nothing else. Keep it dumb.
 *   - We require it to be constructible from those three.
 *   - We require construction to verify the bias is shaped (output-dim x 1) —
 *     catch a bad assembly at build time, not mid-inference.
 *
 * WHAT A LAYER DOES
 *   - We require a forward operation: given an input column vector, produce
 *     W·x + b, then apply ReLU only if this layer's flag says so.
 *   - We require the input's shape to be validated loudly BEFORE computing —
 *     a mismatch here is the transpose-convention bug announcing itself.
 *     Fail loud, fail early.
 *
 * STUDY
 *   - Composition (a Layer HAS-A its matrices), member initializer lists.
 *   - Optional polish: std::move — W1 is 128x784 floats; know whether your
 *     constructor copies it or moves it. Copying works; know which you do.
 * ============================================================================== */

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