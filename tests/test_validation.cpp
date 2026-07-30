#include <cassert>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "matrix.h"
#include "network.h"
#include "weightloader.h"

typedef uint32_t u32;


struct Sample {

    std::vector<float> pixels;
    u32 true_label;
    u32 py_prediction;

};


static std::vector<Sample> read_into_test_cases(const std::string& path) { 

    std::ifstream read_file(path, std::ios::binary);
    if(!read_file) fail("failed on read_file: LINE x - x");

    std::vector<Sample> result;
    pixels.reserve(784);
    //images count ~10000
    u32 count = 0;

    read_file.read(reinterpret_cast<char*>(&count), sizeof(count));
    if(!read_file) fail("failed on read count: LINE ");

    for(u32 i = 0; i < count; i++) {
        Sample sample_; 
        //access pixel bytes
        read_file.read(reinterpret_cast<char*>(sample_.pixels.data()), sizeof(float) * pixels.size());
        if(!read_file) fail("failed to read pixels: LINE ");
        //access true_label bytes
        read_file.read(reinterpret_cast<char*>(sample_.true_label), sizeof(sample_.true_label));
        if(!read_file) fail("failed to read true_label: LINE ");
        //access py_prediction bytes
        read_file.read(reinterpret_cast<char*>(sample_.py_prediction), sizeof(sample_.py_prediction));
        if(!read_file) fail("failed to read py_prediction");
    
        result.push_back(sample_);
    }

    assert_extra_byte(read_file);

    return result;
}


static void test_agreement_with_pytorch() {
    // Arrange: load_network("data/weights.bin"); load data/test_cases.bin.
    // Act: predict every sample; count my_pred == py_pred.
    // Assert: agreement > 0.995 of samples. Print the disagree count —
    //         if it's small and nonzero, inspect a few: near-tie logits?

    network network_ = load_network("data/weights.bin");

    auto samples = read_into_test_cases();


    assert(!"TODO: write test_agreement_with_pytorch");
}

static void test_accuracy_matches_baseline() {
    // Arrange: same loads (THINK: loading twice is wasteful — restructure
    //          so both tests share one loaded dataset. How?)
    // Act: accuracy vs TRUE labels.
    // Assert: within 0.005 of PYTHON_BASELINE.
    assert(!"TODO: write test_accuracy_matches_baseline");
}

int main() {
    test_agreement_with_pytorch();   std::printf("agreement w/ pytorch ok\n");
    test_accuracy_matches_baseline();std::printf("accuracy vs baseline ok\n");
    std::printf("test_validation: ALL PASSED — the project is now real.\n");
    return 0;
}