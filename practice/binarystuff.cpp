#include <fstream>
#include <cstdint>
#include <cassert>
#include <iostream>
#include <vector>
//Write file contents as binary


typedef uint32_t u32;

int temp(){
    //open to write to file
    std::ofstream output("temp.bin", std::ios::binary);

    u32 x = 128;

    //like (char *) in C - read up to sizeof x - reinterpret_cast used for casting between some type to char* for byte reading/writing
    output.write(reinterpret_cast<const char*>(&x), sizeof(x));
    output.close();

    //read chars

    //open to reading and binary mode
    std::ifstream readFile("temp.bin", std::ios::binary);
    u32 read = 0;
    readFile.read(reinterpret_cast<char*>(&read), sizeof(read));

    return 0;
}

void exercise_3(){
    std::vector<float> buff(6);
    for(float x = 0.0f; x < buff.size(); x++){
        buff[x] += x;
    }

    std::ofstream output("othertemp.bin", std::ios::binary);
    output.write(reinterpret_cast<char *>(buff.data()), buff.size() * sizeof(float));
    output.close();

    std::ifstream readFile("othertemp.bin", std::ios::binary);
    readFile.read(reinterpret_cast<char *>(buff.data()), buff.size() * sizeof(float));
    
    for(std::size_t i; i < buff.size(); ++i){
        assert(buff[i] == static_cast<float>(i));
    }

}

void exercise_4(){
    Matrix W(2, 3);
    in.read(reinterpret_cast<char *>(W.getData()), W.getRows() * W.getCols() * sizeof(float));
}



int main(){

u32 x_rows = 128;
u32 y_cols = 784;

//open to writing to file
std::ofstream write_to_file("tempBin.bin", std::ios::binary);

write_to_file.write(reinterpret_cast<const char*>(&x_rows), sizeof(x_rows));
write_to_file.write(reinterpret_cast<const char*>(&y_cols), sizeof(y_cols));

write_to_file.close();

//open file for reading

u32 rows_bytes_read = 0;
u32 cols_bytes_read = 0;

std::ifstream read_from_file("tempBin.bin", std::ios::binary);


read_from_file.read(reinterpret_cast<char *>(&rows_bytes_read), sizeof(rows_bytes_read));

//Will Exit File when thrown an Error to prevent use of -1 on return
if (!read_from_file){
    std::cout << "Failed on read_from_file: NaN rows_bytes_read" << " " << "\n";
    exit(1);
}

read_from_file.read(reinterpret_cast<char *>(&cols_bytes_read), sizeof(cols_bytes_read));
if (!read_from_file){
    std::cout << "Failed on read_from_file: NaN cols_bytes_read" << " " << "\n";
    exit(1);
}


std::cout <<  " " << rows_bytes_read << cols_bytes_read << " " << "\n";
assert(rows_bytes_read == x_rows);
assert(cols_bytes_read == y_cols);

}

