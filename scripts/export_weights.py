import torch # Implement Tensor - Hold n-dimensional arrays + fast matrix arithmatic 
import torch.nn as nn # Neural Network - Functions for bias addition & matrix multiplication
import torch.optim as optim # Implements weight calculus and Adam to optimize gradient steps
from torchvision import datasets, transforms
import struct



# PyTorch Transposes the Matrix -- will have to Transpose back in C++

class MNIST_MLP(nn.Module):
    def __init__(self):
        super(MNIST_MLP, self).__init__()
       
        self.layer1 = nn.Linear(in_features = 784, out_features = 128)
        self.layer2 = nn.Linear(in_features = 128, out_features = 64)
        self.layer3 = nn.Linear(in_features = 64,  out_features = 10)
        self.relu = nn.ReLU()
    
    
    def train():
        #Applying industry standard deviations, will apply transformations to MNIST Images
        transform = transforms.Compose([transforms.ToTensor(), transforms.Normalize((0.1307), (0.3081))])
        train_dataset = datasets.MNIST(root='./data', train = True, download = True, transform = transform)
        # Loads images into training, Shuffle = True to prevent memorizing of order, feeds 64 images at a time from MNIST set
        train_loader = torch.utils.data.DataLoader(train_dataset, batch_size = 64, shuffle = True)
    
        model = MNIST_MLP()
        #Using CEL 0 - 1 to grade guesses from program
        criterion = nn.CrossEntropyLoss()
        #Set learning rate to 0.001 & allow optimizer to access layers for configuration
        optimizer = optim.Adam(model.parameters(), lr = 0.001)
       
        print("Training started...")
        #Re-iterate through the dataset 3 times
        epochs = 3
        for epochs in range(epochs):
            #data is a 4-dimensional tensor storing batch_size, color_channels, pixel grid scale of the 64 images
            #target is the MNIST answer key for the correct prediction
            for batch_index, (data, target) in enumerate(train_loader):
                print("Generating Batch: %d\n", batch_index)
                #Reset to clean state
                optimizer.zero_grad()
                # push data into model and save to output
                #attained data after passing images through layers 
                attain_data = model(data)
                loss_score = criterion(attain_data, target)
                #Get Gradient 
                loss_score.backwards()

    def forward(self, x):
        
       #layer 1 flatten & pass input
       x = torch.flatten(x, start_dim = 1)        
       x = self.layer1(x)
       x = self.relu(x)

       #layer 2 pass
       x = self.layer2(x)
       x = self.relu(x)       
       
       #layer 3 pass
       x = self.layer3(x)
        
       return x
   
   
    def export_weights(model, filename="./data/weights.bin"):
        layers = [model.layer1, model.layer2, model.layer3]

        with open(filename, "wb") as file:
            for idx, layer in enumerate(layers):
                transpose_weight = layer.weight.T.contiguous()
       
                rows = transpose_weight.shape[0]
                cols = transpose_weight.shape[1]
       
                raw_bytes = struct.pack('<II', rows, cols)
                file.write(raw_bytes)
                
                transpose_weight.data.numpy().tofile(file)
                layer.bias.data.numpy().tofile(file)
                
                print(f"Exported layer {idx + 1}")
    
    print("Export complete!")
   
   
   
    if __name__ == "__train__":
        train()