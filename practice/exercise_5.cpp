#include <iostream>
#include <fstream>
#include <cstdint>
#include <vector>
#include <cassert>


using u32 = uint32_t;

static void fail(const char* msg){
    std::cerr << msg << "\n";
    std::exit(1);
}

static void write_fake_layer(const char* path){

    // Layer 0
    
    createFile.write(reinterpret_cast<const char*>(&rows), sizeof(rows));
    createFile.write(reinterpret_cast<const char*>(&cols), sizeof(cols));
    
    createFile.write(reinterpret_cast<const char*>(weights.data()), weights.size() * sizeof(float));
    createFile.write(reinterpret_cast<const char*>(bias.data()), bias.size() * sizeof(float));
    if(!createFile) fail("write failed");
    
    //End Layer 0
    
}

static void write_x_layers(const char* path){
    std::ofstream createFile(path, std::ios::binary);
    if(!createFile) fail("failed on createFile");

    write_fake_layer(createFile, 2, 3, {1, 2, 3, 4, 5, 6}, {10.0f, 20.0f});
    write_fake_layer(createFile, 2, 2, {7, 8, 9, 10}, {30.0f, 40.0f});
}

static void assert_no_leftover(std::ifstream& in){
    char extra = 0;
    if(in.read(&extra, 1)){
        fail("leftover bytes fail");
    }
}

static void load_one_layer(const char* path, std::vector<float>& weights_out, std::vector<float>& bias_out, u32& rows_out, u32& cols_out){

    std::ifstream read_layer(path, std::ios::binary);
    if(!read_layer) fail("open to read failed");

    u32 rows = 0, cols = 0;
    read_layer.read(reinterpret_cast<char*>(&rows), sizeof(rows));
    if(!read_layer) fail("failed at reading rows");
    read_layer.read(reinterpret_cast<char*>(&cols), sizeof(cols));
    if(!read_layer) fail("failed at reading cols");
    
    assert(rows == 2 & cols == 3);

    weights_out.assign(rows * cols, 0.0f);
    read_layer.read(reinterpret_cast<char*>(weights_out.data()), weights_out.size() * sizeof(float));
    if(!read_layer) fail("short read: weights");

    bias_out.assign(rows, 0.0f);
    read_layer.read(reinterpret_cast<char*>(bias_out.data()), bias_out.size() * sizeof(float));
    if(!read_layer) fail("short read: bias");

    assert(read_layer);
    rows_out = rows;
    cols_out = cols;
}

void main() {
    const char* path = "fake_two_layer.bin";
    write_x_layers(path);
    std::vector<float> W, b;
    
    std::ifstream in(path, std::ios::binary);
    if (!in) fail("open for read failed");
    
    //layer 0 
    std::vector<float> W0, b0;
    u32 r0 = 0, c0 = 0;

    
    load_one_layer(in, W0, b0, r0, c0);
    assert(r0 == 2 && c0 ==2);



}


