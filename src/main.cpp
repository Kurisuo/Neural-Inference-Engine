// Smoke test for load_network — run from repo root:
//   mingw32-make smoke
//
// Proves: weights.bin loads, dim asserts pass, leftover check passes,
//         forward returns 10x1. Does NOT prove agreement with PyTorch.

#include <cassert>
#include <cstdio>
#include <iostream>

#include "weightloader.h"

int main(int argc, char** argv) {
    const char* path = (argc > 1) ? argv[1] : "data/weights.bin";

    std::cout << "loading " << path << "...\n";
    network net = load_network(path);

    Matrix input(784, 1);  // zeros — fine for a shape/load smoke test
    Matrix logits = net.forward(input);

    assert(logits.getRows() == 10 && logits.getCols() == 1);

    const std::size_t digit = net.predictDigit(input);
    assert(digit < 10);

    std::cout << "logits shape: " << logits.getRows() << "x" << logits.getCols()
              << "\n";
    std::cout << "predictDigit(zeros) = " << digit << "\n";
    std::cout << "load_network smoke ok\n";
    return 0;
}
