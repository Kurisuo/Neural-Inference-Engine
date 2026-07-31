// This file used to hardcode `python_baseline = 0.9733`, taken from
// tests/test_export_weights.py::test_model_accuracy. That was wrong, and it
// was wrong in a way that would have looked like a C++ regression:
//
//   test_model_accuracy() calls train(), which builds a FRESH randomly
//   initialised model and measures ITS accuracy. data/weights.bin holds a
//   model from a different training run. Different init, different weights,
//   different accuracy. 0.9733 was never the baseline for the network under
//   test — it was 39 images away from it (9733 vs 9694), and the old
//   tolerance assert passed by a margin of 0.0011. One retrain and the test
//   fails for reasons that have nothing to do with the C++.
//
// The correct baseline is already inside test_cases.bin: py_prediction is
// PyTorch's own argmax for the exact model that was exported, so counting
// (py_prediction == true_label) IS PyTorch's accuracy on the model under
// test. Derive it at runtime; never hardcode it.
//
// This also lets the check be EXACT rather than tolerance-based. If argmax
// agreement is 100%, then the C++ and PyTorch correct-counts are the same
// number by necessity — same predictions on the same labels cannot score
// differently. A tolerance was hiding that relationship.

#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "matrix.h"
#include "network.h"
#include "weightloader.h"

typedef uint32_t u32;

// Lowest believable accuracy for a trained MLP on MNIST
static const double SANITY_FLOOR = 0.95;

// Required argmax agreement with PyTorch. Same weights + same math => same answer
static const double AGREEMENT_THRESHOLD = 0.995;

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

    result.reserve(count);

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
        result.push_back(std::move(sample_));
    }

    assert_extra_byte(read_file);

    return result;
}

struct EvalResult {
    std::size_t total       = 0;  // samples evaluated
    std::size_t agreement   = 0;  // my_pred == py_prediction
    std::size_t cpp_correct = 0;  // my_pred == true_label
    std::size_t py_correct  = 0;  // py_prediction == true_label  <- the real baseline
};

static EvalResult evaluate(network& net, const std::vector<Sample>& samples) {

    EvalResult r;
    r.total = samples.size();

    for(std::size_t i = 0; i < samples.size(); i++){

        Matrix convert_pixels(784, 1);

        for(std::size_t k = 0; k < 784; k++){
            convert_pixels.at(k, 0) = samples[i].pixels[k];
        }

        std::size_t my_prediction = net.predictDigit(convert_pixels);

        if(my_prediction == samples[i].py_prediction) r.agreement++;
        if(my_prediction == samples[i].true_label)    r.cpp_correct++;
        if(samples[i].py_prediction == samples[i].true_label) r.py_correct++;
    }

    return r;
}

static void test_agreement_with_pytorch(const EvalResult& r) {

    const std::size_t disagreements = r.total - r.agreement;
    const double agreement_rate = r.agreement / (double)r.total;

    std::printf("  agreement    : %zu/%zu (%.4f), %zu disagreement(s)\n",
                r.agreement, r.total, agreement_rate, disagreements);

    // A handful of disagreements would be float near-ties, not necessarily a
    // bug. Thousands would mean a real defect (transpose, normalisation, ...).
    assert(agreement_rate > AGREEMENT_THRESHOLD);
}

static void test_accuracy_matches_baseline(const EvalResult& r) {

    // Derived from the data, NOT hardcoded: this is PyTorch's accuracy on the
    // exact model in data/weights.bin.
    const double python_baseline = r.py_correct  / (double)r.total;
    const double cpp_accuracy    = r.cpp_correct / (double)r.total;

    std::printf("  pytorch acc  : %zu/%zu (%.4f)  <- derived from test_cases.bin\n",
                r.py_correct, r.total, python_baseline);
    std::printf("  c++ acc      : %zu/%zu (%.4f)\n",
                r.cpp_correct, r.total, cpp_accuracy);

    // Tripwire for a bad/untrained export, independent of the C++ engine.
    assert(python_baseline > SANITY_FLOOR);

    // argmax agreement forces identical correct counts, so demand exact equality rather than a tolerance.
    if(r.agreement == r.total){
        assert(r.cpp_correct == r.py_correct);
    }


    assert(std::abs(cpp_accuracy - python_baseline) < 0.005);
}

int main() {
    // Load ONCE. Both checks read the same evaluation
    network net = load_network("data/weights.bin");
    auto samples = read_into_test_cases("data/test_cases.bin");

    const EvalResult r = evaluate(net, samples);

    test_agreement_with_pytorch(r);   std::printf("agreement w/ pytorch ok\n");
    test_accuracy_matches_baseline(r);std::printf("accuracy vs baseline ok\n");
    std::printf("test_validation: ALL PASSED — the project is now real.\n");
    return 0;
}
