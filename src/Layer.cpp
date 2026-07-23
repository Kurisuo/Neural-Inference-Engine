#include "layer.h"

#include "activations.h"
#include <cassert>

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

  * WHAT A LAYER DOES
 *   - We require a forward operation: given an input column vector, produce
 *     W·x + b, then apply ReLU only if this layer's flag says so.
 *   - We require the input's shape to be validated loudly BEFORE computing —
 *     a mismatch here is the transpose-convention bug announcing itself.
 *     Fail loud, fail early.
 * ============================================================================== */


layer::layer(Matrix weightMatrix, Matrix biasVector, bool activateRELU) : weights_(weightMatrix), bias_(biasVector), use_relu_(activateRELU) {}






