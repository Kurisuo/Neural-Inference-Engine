#include <cstdint>

//fixed size of 4 bytes
uint32_t rows = 0;
uint32_t cols = 0;
std::size_t read_bytes = sizeof(uint32_t);
std::size_t weight_bytes = rows * cols * sizeof(float);

