#ifndef LAYER_H
#define LAYER_H

#include "matrix.h"

/* ============================== STUDY BANK ==============================
 * PHASE 2.
 *
 * Concepts:
 *   - Composition: a Layer OWNS its weight matrix W, bias vector b, and a
 *     flag for whether to apply ReLU. Nothing else. Keep it dumb.
 *   - Member initializer lists (the `: W_(...), b_(...)` syntax) — the
 *     idiomatic way to initialize members. Look it up if unfamiliar.
 *   - std::move (nice-to-have): W1 is 128x784 floats. Look up move
 *     semantics to avoid copying it into the Layer. Copying also works —
 *     just know which one you're doing.
 *
 * The math — this IS the engine (context doc §2):
 *     z = W · x + b        then        a = ReLU(z)   [only if flagged]
 * Shapes, layer 1:  (128x784)·(784x1) + (128x1) -> (128x1)
 *
 * THINK: forward() should be roughly three calls into code you already
 * built (Matrix + activations). If it's longer, something leaked in.
 * ======================================================================= */
class Layer {
public:
    Layer(Matrix W, Matrix b, bool apply_relu);

    // input must be (W.cols() x 1). assert that — a shape mismatch here is
    // the transpose-convention bug announcing itself. Fail loudly.
    Matrix forward(const Matrix& input) const;

    // TODO(you): accessors (e.g. output_size()) if your tests/loader want
    // them. Add only what you actually use.

private:
    Matrix W_;
    Matrix b_;
    bool apply_relu_;
};

#endif // LAYER_H