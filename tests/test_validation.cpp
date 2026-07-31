#include <cassert>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>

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
    //images count ~10000
    u32 count = 0;

    read_file.read(reinterpret_cast<char*>(&count), sizeof(count));
    if(!read_file) fail("failed on read count: LINE ");

    for(u32 i = 0; i < count; i++) {
        Sample sample_; 
        sample_.pixels.resize(784);
       
        //access pixel bytes
        read_file.read(reinterpret_cast<char*>(sample_.pixels.data()), sizeof(float) * sample_.pixels.size());
        if(!read_file) fail("failed to read pixels: LINE ");
        //access true_label bytes
        read_file.read(reinterpret_cast<char*>(&sample_.true_label), sizeof(sample_.true_label));
        if(!read_file) fail("failed to read true_label: LINE ");
        //access py_prediction bytes
        read_file.read(reinterpret_cast<char*>(&sample_.py_prediction), sizeof(sample_.py_prediction));
        if(!read_file) fail("failed to read py_prediction");
    
        //push back sample per image
        result.push_back(sample_);
    }

    assert_extra_byte(read_file);

    return result;
}

static void test_agreement_with_pytorch() {

    std::size_t counter = 0;
    network network_ = load_network("data/weights.bin");

    auto samples = read_into_test_cases("data/test_cases.bin");

    for(std::size_t i = 0; i < samples.size(); i++){
        
        Matrix convert_pixels(784, 1);

        for(std::size_t k = 0; k < 784; k++){
            convert_pixels.at(k, 0) = samples[i].pixels[k];
        }

        std::size_t my_prediction = network_.predictDigit(convert_pixels);

        if(my_prediction == samples[i].py_prediction){
            counter++;
        }
    }

    assert((counter/(double)samples.size()) > 0.995);
}

static void test_accuracy_matches_baseline() {

    const double python_baseline = 0.9733;

    std::size_t counter = 0;
    network network_ = load_network("data/weights.bin");

    auto samples = read_into_test_cases("data/test_cases.bin");


    for(std::size_t i = 0; i < samples.size(); i++){
        
        Matrix convert_pixels(784, 1);

        for(std::size_t k = 0; k < 784; k++){
            convert_pixels.at(k, 0) = samples[i].pixels[k];
        }

        std::size_t my_prediction = network_.predictDigit(convert_pixels);

        if(my_prediction == samples[i].true_label){
            counter++;
        }
    }


    auto cpp_accuracy = counter / (double)samples.size();
    assert(std::abs(cpp_accuracy - python_baseline) < 0.005);
}

int main() {
    test_agreement_with_pytorch();   std::printf("agreement w/ pytorch ok\n");
    test_accuracy_matches_baseline();std::printf("accuracy vs baseline ok\n");
    std::printf("test_validation: ALL PASSED — the project is now real.\n");
    return 0;
}