#include "layer.h"

#include "activations.h"
#include <cassert>

/* THINK (constructor):
 * - Member init list. If you studied std::move, this is where it earns
 *   its keep.                                                           */
Layer::Layer(Matrix W, Matrix b, bool apply_relu)
    : W_(W), b_(b), apply_relu_(apply_relu) {
    // TODO(you): (optional) upgrade the two copies above to moves.
    // TODO(you): assert b_ is (W_.rows() x 1) — catch bad construction here.
}

/* THINK (forward):
 * - Order of operations: multiply, then add, then (maybe) activate.
 * - assert input shape (W_.cols() x 1) BEFORE computing.
 * - Whether ReLU mutates or copies depends on the API you chose in
 *   activations.h — this is where that decision bites.                  */
Matrix Layer::forward(const Matrix& input) const {
    // TODO(you)
    (void)input;
    return Matrix(0, 0); // placeholder
}