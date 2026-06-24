import torch # Implement Tensor - Hold n-dimensional arrays + fast matrix arithmatic 
import torch.nn as nn # Neural Network - Functions for bias addition & matrix multiplication
import torch.optim as optim # Implements weight calculus and Adam to optimize gradient steps
from torchvision import datasets, transforms
import struct


# PyTorch Transposes the Matrix -- will have to Transpose back in C++

class MNIST_MLP(nn.Module):
    def __init__(self):
        super(MNIST_MLP, self).__init__()
    
    
    def forward(self, x):
        
        
        return x