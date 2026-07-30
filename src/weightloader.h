#ifndef WEIGHTLOADER_H
#define WEIGHTLOADER_H

#include <string>
#include <iostream>
#include <fstream>
#include <cstdint>

#include "network.h"

/* ========================= STOP — READ FIRST =========================
 * THE TRANSPOSE CONVENTION (§3 of your context doc: "the worst bug in
 * this project"). Before writing ANY code in this file:
 *
 *   1. Open scripts/export_weights.py.
 *   2. Find the line that writes weight data. Does it write `weight`
 *      (PyTorch native, out x in) or `weight.T` (in x out)?
 *   3. Write the answer here and never touch it again:
 *
 *          MY EXPORT WRITES: _128 x 784_
 *
 * Everything in this file must match that answer:
 *   - native (out x in): layer-1 header reads (128, 784); the matrix is
 *     usable as-is; z = W·x works directly. No transpose anywhere.
 *   - transposed (in x out): layer-1 header reads (784, 128); either
 *     transpose() once right after loading, or write your matmul calls
 *     to consume the flipped layout. Pick ONE strategy.
 * Your pytest test_export_format pins this contract on the Python side;
 * this file is the C++ side of the same contract.
 * =====================================================================
 *
 * ============================ STUDY BANK =============================
 * PHASE 3.
 *
 * Binary input in C++ (the whole skill of this file):
 *   - std::ifstream opened with std::ios::binary — find out what text
 *     mode would silently do to your bytes without it.
 *   - file.read(reinterpret_cast<char*>(dest), num_bytes) — the one
 *     weird trick of C++ binary I/O. Look up: reinterpret_cast, and why
 *     read() insists on char*.
 *   - Fixed-width ints: uint32_t from <cstdint>. sizeof() arithmetic to
 *     know how many bytes each read is.
 *   - Reading a float block straight into a std::vector: resize it, then
 *     read into vector.data(). Look up: "read binary file into
 *     std::vector".
 *   - CHECK THE STREAM after every read: if (!file) { fail loudly }.
 *     A truncated file must be an error, never silently-loaded garbage.
 *     THINK: throw? return an error? exit with a message? Pick a policy.
 *   - Endianness: the export wrote little-endian ('<'). x86 and Apple
 *     Silicon are both little-endian, so raw reads line up — but know
 *     that this is an ASSUMPTION you are making, not luck.
 *
 * File layout (what export_weights.py wrote — 3 layers back to back):
 *     [uint32 rows][uint32 cols]            <- 8-byte header, '<II'
 *     [rows * cols  float32]                <- weights, row-major
 *     [??? float32]                         <- biases
 *   THINK: how many floats is the bias block? It's the layer's OUTPUT
 *   size — which of rows/cols that is depends on YOUR convention above.
 *
 * Assembly duty: this is where apply_relu gets decided — true, true,
 * FALSE for the three layers (see network.h).
 *
 * Header-only note: a free function defined in a .h needs `inline`
 * (look up: One Definition Rule). Or split a weightloader.cpp. Your call.
 * ===================================================================== */

// Suggested API — implement one:
//
//   Network load_network(const std::string& path);
//
// TODO(you): declare it (mind the inline/ODR note), then implement:
//   loop 3 times { read header -> sanity-check dims -> read weights ->
//   read biases -> build Matrix objects -> add Layer with correct
//   apply_relu flag }.
// THINK: a sanity check worth its weight in gold — after all reads,
// is the file fully consumed? Leftover bytes mean your layout
// understanding is wrong.


static void fail(const char* msg){
    std::cerr << msg << "\n";
    std::exit(1);
}


inline void assert_extra_byte(std::ifstream& in){
    char extraByte = 0;
    if(in.read(extraByte&, 1)){
        fail("failed on assert extra byte");
    }
}


inline network load_network(const std::string& path){

    //Open file path to write binary
    std::ofstream createFile(path, std::ios::binary);
    if(!createFile) fail("failed on createFile: LINE 97 - 98");
    


}




#endif // WEIGHTLOADER_H