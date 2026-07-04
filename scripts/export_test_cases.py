import torch
from export_weights import MNIST_MLP, export_weights

def test_something():
    x = make_input()
    result = my_function(x)
    assert result == 42
    

def test_forward_output_shape():
    model = MNIST_MLP()
    fake_batch = torch.randn(8, 1, 28, 28)
    
    
    