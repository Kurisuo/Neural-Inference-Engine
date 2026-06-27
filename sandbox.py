import torch as torch
import torch.nn as nn
import struct
import numpy as np

# does not implement hidden layers
    
#define first Linear Layer with 3 in features and 2 out features

layer = nn.Linear(in_features = 3, out_features = 2) 

#override with my numberstor
layer.weight.data = torch.tensor([[1.0, -1.0, 2.0], [0.0, 3.0, -1.0]]) #Override auto-tensor
layer.bias.data = torch.tensor([0.0, 1.0])

#pass in my dummy input
dummy_input = torch.tensor([2.0, 1.0, -1.0])
result = layer(dummy_input) #passes dummy input through our first layer 

print("output (z1): ", result)

#save brain to binary
with open("toy_weights.bin", "wb") as file:
    # 2 rows, 3 columns, pack info two little endian unsigned ints
    raw_bytes = struct.pack('<II', 2, 3) # Little Endian & 4-byte unsigned int
    # write packed bytes to file
    file.write(raw_bytes)
    # dump raw float butes
    layer.weight.data.numpy().tofile(file)
    layer.bias.data.numpy().tofile(file)

print("Saved .bin successfully")
