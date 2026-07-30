#ifndef WEIGHTLOADER_H
#define WEIGHTLOADER_H

#include <string>
#include <iostream>
#include <fstream>
#include <cstdint>
#include <utility>
#include <cstdlib>
#include <cassert>

#include "network.h"

typedef uint32_t u32;

inline static void fail(const char* msg){
    std::cerr << msg << "\n";
    std::exit(1);
}


inline void assert_extra_byte(std::ifstream& in){
    char extraByte = 0;
    if(in.read(&extraByte, 1)){
        fail("failed on assert extra byte");
    }
}

inline network load_network(const std::string& path){
    //create network
    network network_;

    //Open file path to read binary
    std::ifstream createFile(path, std::ios::binary);
    if(!createFile) fail("failed on createFile: LINE 35 - 36\n");

    //Iterate through hidden layers - flag ReLU off on i == 2
    for(std::size_t i = 0; i < 3; ++i){
        
        u32 rows = 0;
        u32 cols = 0;

        //Read through file generated in python -- 
        createFile.read(reinterpret_cast<char*>(&rows), sizeof(rows)); //Get Rows Info Chunk
        if(!createFile) fail("failed on reading rows: LINE 45 - 46\n");
        createFile.read(reinterpret_cast<char*>(&cols), sizeof(cols)); //Get Cols Info Chunk
        if(!createFile) fail("failed on reading cols: LINE 47 - 48\n");

        switch(i) {
            case 0:
                assert(rows == 128 && cols == 784);
                break;
            case 1:
                assert(rows == 64 && cols == 128);
                break;
            case 2:
                assert(rows == 10 && cols == 64);
                break;
        }

        //Setting matrix sizes after dimension fetch
        Matrix weights(rows, cols);
        createFile.read(reinterpret_cast<char*>(weights.getData()), rows * cols * sizeof(float));
        if(!createFile) fail("failed on reading weights: LINE 64 - 65");

        Matrix bias(rows, 1);
        createFile.read(reinterpret_cast<char*>(bias.getData()), sizeof(float) * rows);
        if(!createFile) fail("failed on reading bias: LINE 68 - 69");

        //Reference: layer(Matrix weightMatrix, Matrix biasVector, bool activateRELU);
        layer layer_(std::move(weights), std::move(bias), i != 2);
        network_.addLayer(std::move(layer_));
    }

    assert_extra_byte(createFile);
    return network_;
}

#endif 