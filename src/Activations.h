#ifndef ACTIVATIONS_H
#define ACTIVATIONS_H

#include "matrix.h"

/* ============================== STUDY BANK ==============================
 * PHASE 2 (small file, two functions, two classic bugs waiting).
 *
 * ReLU(v) = max(0, v), element-wise. The math is trivial; the choices are
 * API design:
 *   - In-place (mutate the Matrix you're given) or return a modified copy?
 *     Pick ONE and stay consistent — Layer::forward depends on your choice.
 *   - std::max(0.0f, v): why does std::max(0, v) fail to compile when v is
 *     float? Look up: std::max template argument deduction.
 *
 * argmax(v): index of the largest element of a column vector (n x 1).
 *   - CLASSIC BUG: initialize best_value from the FIRST ELEMENT, not from
 *     0.0f. Ask: what does the 0.0f version return when every logit is
 *     negative? (test_activations.cpp sets this exact trap.)
 *   - Ties: first occurrence wins (matches PyTorch's argmax).
 *   - assert the input really is n x 1.
 *
 * Header-only note: if you define functions in this header, look up the
 * One Definition Rule (ODR) and the `inline` keyword — or add an
 * activations.cpp instead. Your call; know why you chose it.
 *
 * Architecture reminder: the LAST layer gets NO ReLU. argmax runs on raw
 * logits (softmax is monotonic — skipping it can't change the winner).
 * ======================================================================= */

// TODO(you): declare (and maybe define) relu — you pick the exact signature
//            per your in-place-vs-copy decision above.

// TODO(you): int argmax(const Matrix& v);

#endif // ACTIVATIONS_H