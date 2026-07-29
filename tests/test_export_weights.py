import struct 
import sys
from pathlib import path 

import pytest
import torch 

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))

from export_weights import MNIST_MLP, export_weights, train

def test_forward_output_shape():
    # Arrange: MNIST_MLP(), input torch.randn — check forward() first:
    #          does it expect (N, 1, 28, 28) or already-flat (N, 784)?
    # Act: model(x)
    # Assert: output.shape == (batch, 10)

    


    raise NotImplementedError("TODO: write test_forward_output_shape")

def test_export_format_roundtrip(tmp_path):
    # Arrange: small/untrained model; export to tmp_path / "weights.bin"
    # Act: open binary, read 8 bytes, struct.unpack('<II', header)
    # Assert: (rows, cols) match layer-1 under Landmine 1
    #         (native out×in => 128, 784) OR (transposed => 784, 128)
    # Pin the answer in WeightLoader.h's blank once you know it.
    raise NotImplementedError("TODO: write test_export_format_roundtrip")

def test_model_accuracy():
    # Arrange/Act: train(), evaluate on MNIST test set
    # Assert: accuracy > 0.95
    # ALSO: write the measured number into PROJECT_CONTEXT / validation
    #       baseline — Phase 3 needs it. Slow test; that's expected.
    raise NotImplementedError("TODO: write test_model_accuracy")
