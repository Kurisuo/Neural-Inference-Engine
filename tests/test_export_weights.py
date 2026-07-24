"""Phase 0 — pytest for the PyTorch train + export pipeline.

Run from repo root (after installing deps / activating venv):
    pytest tests/test_export_weights.py -v

WHAT TO TEST (from PROJECT_CONTEXT_1.md § Phase 0):
  1. Forward output shape — untrained MNIST_MLP, batch in, shape (N, 10) out.
  2. Export format round-trip — write to tmp_path, read first 8 bytes,
     struct.unpack('<II', ...), assert (rows, cols) match layer 1 under
     YOUR Landmine 1 convention.
  3. Model accuracy — train, evaluate MNIST test set, assert > 0.95.

WHAT NOT TO TEST: Adam, .backward(), nn.Linear internals.
"""

# TODO(you): import pytest, torch, struct, and MNIST_MLP / export helpers
#            from scripts/export_weights.py (adjust sys.path or package layout).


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
