#include <cassert>
#include <cstdio>
#include <cmath>

#include "activations.h"
#include "layer.h"
#include "matrix.h"
#include "network.h"


static bool approx(float a, float b, float eps = 1e-6f) {
    return std::fabs(a - b) < eps;
}

static void test_layer_forward_relu_on() {

    Matrix weight(2, 2);
    weight.at(0, 0) = 1;
    weight.at(0, 1) = 0;
    weight.at(1, 0) = 0;
    weight.at(1, 1) = -1;

    Matrix bias(2, 1);
    bias.at(0, 0) = 0;
    bias.at(1, 0) = 1;
    
    Matrix input_(2, 1);
    input_.at(0, 0) = 2;
    input_.at(1, 0) = 3;

    layer layer_(weight, bias, true);
    Matrix output = layer_.forward(input_);

    //After ReLU: [2, 0] (top to bottom)


    assert(output.getCols() == 1 && output.getRows() == 2);
    assert(approx(output.at(0, 0), 2.0f));
    assert(approx(output.at(1, 0), 0.0f));
}

static void test_layer_forward_relu_off() {


    Matrix weight(2, 2);
    weight.at(0, 0) = 1;
    weight.at(0, 1) = 0;
    weight.at(1, 0) = 0;
    weight.at(1, 1) = -1;

    Matrix bias(2, 1);
    bias.at(0, 0) = 0;
    bias.at(1, 0) = 1;
    
    Matrix input_(2, 1);
    input_.at(0, 0) = 2;
    input_.at(1, 0) = 3;

    layer layer_(weight, bias, false);

    Matrix output = layer_.forward(input_);
    
    assert(output.getCols() == 1 && output.getRows() == 2);
    assert(approx(output.at(0, 0), 2.0f));
    assert(approx(output.at(1, 0), -2.0f  ));
}


static void test_two_layer_chain() {

    Matrix weight(2, 2);
    weight.at(0, 0) = 1;
    weight.at(0, 1) = 0;
    weight.at(1, 0) = 0;
    weight.at(1, 1) = -1;

    Matrix bias(2, 1);
    bias.at(0, 0) = 0;
    bias.at(1, 0) = 1;

    Matrix weight_2(2, 2);
    weight_2.at(0, 0) = 2;
    weight_2.at(0, 1) = 0;
    weight_2.at(1, 0) = 0;
    weight_2.at(1, 1) = -2;

    Matrix bias_2(2, 1);
    bias_2.at(0, 0) = 0;
    bias_2.at(1, 0) = 2;
    
    Matrix input_(2, 1);
    input_.at(0, 0) = 2;
    input_.at(1, 0) = 3;

    layer layer_(weight, bias, true);
    layer layer_2(weight_2, bias_2, false);
    network network_;

    network_.addLayer(layer_);
    network_.addLayer(layer_2);

    Matrix output = network_.forward(input_);

    assert(output.getCols() == 1 && output.getRows() == 2);
    assert(approx(output.at(0, 0), 4.0f));
    assert(approx(output.at(1, 0), 2.0f));
}

static void test_predict_end_to_end() {

    Matrix weight(2, 2);
    Matrix bias(2, 1);
    Matrix input(2, 1);

    weight.at(0, 0) = 5;
    weight.at(0, 1) = -2;
    weight.at(1, 0) = 1;
    weight.at(1, 1) = -2;

    bias.at(0, 0) = 2;
    bias.at(1, 0) = -4;

    input.at(0, 0) = -2;
    input.at(1, 0) = -3;
  

    layer layer_(weight, bias, false);
    network network_;
    network_.addLayer(layer_);
    
    ARGMAX(network_.forward(input));


    assert(!"TODO: write test_predict_end_to_end");
}

int main() {
    test_layer_forward_relu_on();  std::printf("layer relu-on   ok\n");
    test_layer_forward_relu_off(); std::printf("layer relu-off  ok\n");
    test_two_layer_chain();        std::printf("two-layer chain ok\n");
    test_predict_end_to_end();     std::printf("predict e2e     ok\n");
    std::printf("test_network: ALL PASSED\n");
    return 0;
}