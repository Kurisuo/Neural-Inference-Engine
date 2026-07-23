#include "network.h"

#include "activations.h"
#include <cassert>

/* ==================== REQUIREMENTS — network.cpp (Phase 2) ====================
 * APPEND
 *   - We require appended layers to preserve insertion order — order IS the
 *     architecture.
 *
 * FORWARD
 *   - We require an empty network to fail loudly rather than "return" something.
 *   - We require one loop and one Matrix variable that starts as the input and
 *     is replaced by each layer's output in turn. That's the entire function —
 *     the output of layer k is the input of layer k+1.
 *
 * PREDICT
 *   - We require exactly: one forward, one argmax, return the index.
 *     Resist doing anything more here.
 * ============================================================================== */