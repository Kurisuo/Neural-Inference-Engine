#include "network.h"

#include "activations.h"
#include <cassert>

/* THINK (add_layer):
 * - push_back vs emplace_back — look up the difference; either works.   */
void Network::add_layer(Layer layer) {
    // TODO(you)
    (void)layer;
}

/* THINK (forward):
 * - assert the network isn't empty.
 * - Start with the input; run it through each layer in order; return
 *   whatever falls out of the last one. That's the entire function.     */
Matrix Network::forward(const Matrix& input) const {
    // TODO(you)
    (void)input;
    return Matrix(0, 0); // placeholder
}

/* THINK (predict):
 * - One call to forward(), one call to argmax(). Resist doing more.     */
int Network::predict(const Matrix& input) const {
    // TODO(you)
    (void)input;
    return -1; // placeholder
}