import torch 
import torch.nn as nn 
import torch.optim as optim 
from torchvision import datasets, transforms
import struct
from export_weights import train, export_weights


def main():
    model = train()
    export_weights(model, "data/weights.bin")

    transform = transforms.Compose(
        [transforms.ToTensor(), transforms.Normalize((0.1307,), (0.3081,))]
    )

    #We are not training the model here just testing for its accuracy - must match C++
    test_dataset = datasets.MNIST(
        root="./data",
        train=False,      
        download=True,
        transform=transform,
    )

    test_loader = torch.utils.data.DataLoader(
        test_dataset,
        batch_size=64,
        shuffle=False,   
    )

    model.eval()
    with open("data/test_cases.bin", "wb") as f:
        count = len(test_dataset)          # should be 10000
        f.write(struct.pack("<I", count))  # "<I" = little-endian uint32
        print("wrote count header:", count)

        with torch.no_grad():
            for data, target in test_loader:
            
                logits = model(data)
                preds = logits.argmax(dim=1)
            
                for i in range(data.size(0)):
                    data[i].reshape(-1).numpy().astype("float32").tofile(f)
                    f.write(struct.pack("<I", int(target[i])))
                    f.write(struct.pack("<I", int(preds[i])))


    print("done writing data/test_cases.bin")

    with open("data/test_cases.bin", "rb") as f:
        (count_read,) = struct.unpack("<I", f.read(4))
        print("read back count:", count_read)
    import os
    print("file size bytes:", os.path.getsize("data/test_cases.bin"))

if __name__ == "__main__":
    main()