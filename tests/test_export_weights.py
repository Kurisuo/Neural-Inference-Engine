import struct 
import sys
from pathlib import Path 
from torchvision import datasets, transforms

import pytest
import torch 

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))

from export_weights import MNIST_MLP, export_weights, train

def test_forward_output_shape():

    model = MNIST_MLP()

    #create tensor of random values
    tensor_ = torch.randn(8, 1, 28, 28)
    #pass forward and flatten tensor
    result = model.forward(tensor_)
    #assert shape - 8 batch images & 10 logits
    assert(result.shape == (8, 10))


def test_export_format_roundtrip(tmp_path):

    model = MNIST_MLP()
    path = tmp_path / "weights.bin"
    export_weights(model, path)
    #reading binary
    with open(path, "rb") as file_:
        #read the 8 bytes
        bytesRead = file_.read(8)
    rows, cols = struct.unpack("<II", bytesRead)
    assert (rows, cols) == tuple(model.layer1.weight.shape)


def test_model_accuracy():
    # WARNING: train() builds a FRESH randomly-initialised model, so the number
    # printed here belongs to THIS run only. It is NOT the accuracy of the model
    # in data/weights.bin, and it must never be copied into
    # tests/test_validation.cpp as a baseline -- doing that once put a constant
    # in the gate that was 39 images away from the model under test.
    #
    # The C++ gate derives PyTorch's accuracy at runtime from test_cases.bin
    # instead. This test only asserts that training works at all.
    model = train()
    
    transform = transforms.Compose(
        [transforms.ToTensor(), transforms.Normalize((0.1307,), (0.3081,))]
    )

    test_dataset = datasets.MNIST(root="./data", train = False, download=True, transform=transform)
    test_loader = torch.utils.data.DataLoader(test_dataset, batch_size=64, shuffle=False)
    model.eval()

    correct = 0
    total = 0
    #no back propogation
    with torch.no_grad():
        for data, target in test_loader:
            logits = model(data)
            prediction = logits.argmax(dim=1)
            correct += (prediction == target).sum().item()
            total += target.size(0)

    # accuracy = correct / total test images
    accuracy = correct/total
    print("test accuracy: ", accuracy)
    assert(accuracy > 0.95)