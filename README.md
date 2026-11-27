# C++ Neural Network

This is a minimal artificial neural network written from scratch in C++ using only the standard library. It shows how forward propagation and backpropagation work using simple examples.

- **Architecture:** Fully connected feed-forward neural network, also called a Multilayer Perceptron (MLP). Every neuron in one layer connects to every non-bias neuron in the next layer.
- **Learning type:** Supervised learning with backpropagation.
- **Optimization:** Online (per-sample) gradient descent with momentum. Weights are updated after each training sample rather than in mini-batches.
- **Activation function:** Hyperbolic tangent (tanh), which outputs values in [-1.0, 1.0].
- **Error metric:** Root Mean Square (RMS) error per sample
- **Default task:** Learning the 2-input XOR logic gate using a 2 4 1 topology (2 inputs, 4 hidden neurons, 1 output).

## Repository Files

- `neural-net.cpp`: Core neural network implementation (TrainingData, Net, Neuron, Connection) and training loop.
- `makeTrainingSample.cpp`: Generates 2,001 random XOR training samples with topology: 2 4 1.
- `out.txt`: Recorded output from a full training run.

## Project Workflow

```mermaid
flowchart LR
    Gen["makeTrainingSample.cpp<br/>Generates XOR samples"] -->|stdout redirected to| Data["trainingData.txt<br/>topology + in/out pairs"]
    Data -->|read by TrainingData| Net["neural-net.cpp<br/>Trains Net and prints error"]
```

## C++ Code Structure

The program models the network using object-oriented C++ classes (`Net`, `Neuron`, `TrainingData`) and a small `Connection` struct. `Layer` is a type alias for `vector<Neuron>`.

```mermaid
classDiagram
    class TrainingData {
        -ifstream m_trainingDataFile
        +TrainingData(filename)
        +isOpen() bool
        +isEof() bool
        +getTopology(topology)
        +getNextInputs(inputVals) unsigned
        +getTargetOutputs(targetOutputVals) unsigned
    }

    class Net {
        -vector~Layer~ m_layers
        -double m_error
        -double m_recentAverageError
        -double m_recentAverageSmoothingFactor
        +Net(topology)
        +feedForward(inputVals)
        +backProp(targetVals)
        +getResults(resultVals)
        +getRecentAverageError() double
    }

    class Neuron {
        -static double eta
        -static double alpha
        -double m_outputVal
        -vector~Connection~ m_outputWeights
        -unsigned m_myIndex
        -double m_gradient
        +Neuron(numOutputs, myIndex)
        +feedForward(prevLayer)
        +calcOutputGradients(targetVal)
        +calcHiddenGradients(nextLayer)
        +updateInputWeights(prevLayer)
    }

    class Connection {
        <<struct>>
        +double weight
        +double deltaWeight
    }

    Net "1" *-- "many" Neuron : m_layers (vector~Layer~)
    Neuron "1" *-- "many" Connection : m_outputWeights
    Net ..> TrainingData : reads topology and samples in main()
```

For the default `topology: 2 4 1`, the network looks like this:

```mermaid
flowchart LR
    subgraph L0["Input Layer (2 + 1 bias)"]
        I0(["I0"])
        I1(["I1"])
        B0(["Bias = 1.0"])
    end

    subgraph L1["Hidden Layer (4 + 1 bias)"]
        H0(["H0"])
        H1(["H1"])
        H2(["H2"])
        H3(["H3"])
        B1(["Bias = 1.0"])
    end

    subgraph L2["Output Layer (1 + 1 unused bias)"]
        O0(["O0"])
        B2(["Bias = 1.0"])
    end

    I0 & I1 & B0 -->|"m_outputWeights[j]"| H0 & H1 & H2 & H3
    H0 & H1 & H2 & H3 & B1 -->|"m_outputWeights[0]"| O0
```

## Training Loop Flow

For every sample in the data file, `main()` runs this sequence:

```mermaid
sequenceDiagram
    participant M as main()
    participant T as TrainingData
    participant N as Net
    participant Neu as Neuron

    M->>T: getTopology(topology)
    M->>N: Net(topology)

    loop Each training pass
        M->>T: getNextInputs(inputVals)
        M->>N: feedForward(inputVals)
        N->>Neu: latch input layer outputs
        N->>Neu: feedForward(prevLayer) using tanh(sum)

        M->>N: getResults(resultVals)
        M->>T: getTargetOutputs(targetVals)

        M->>N: backProp(targetVals)
        Note over N: 1. Compute RMS error and recent average error
        N->>Neu: 2. calcOutputGradients(targetVals[n])
        N->>Neu: 3. calcHiddenGradients(nextLayer) back-to-front
        N->>Neu: 4. updateInputWeights(prevLayer) with eta=0.15, alpha=0.5
    end
```

### Formulas Used in `neural-net.cpp`

- **Activation:** `tanh(x)` with derivative `1.0 - y * y` (where `y = m_outputVal`).
- **Output gradient:** `(targetVal - m_outputVal) * (1.0 - m_outputVal * m_outputVal)`.
- **Hidden gradient:** `sumDOW(nextLayer) * (1.0 - m_outputVal * m_outputVal)`.
- **Weight update:** `newDeltaWeight = eta * prevOutput * m_gradient + alpha * oldDeltaWeight`, with `eta = 0.15` (learning rate) and `alpha = 0.5` (momentum).

## Build and Run

Compile both programs with `g++`:

```bash
g++ makeTrainingSample.cpp -o makeTrainingSample
g++ neural-net.cpp -o neural-net
```

Generate the training file and run the network:

```bash
./makeTrainingSample > trainingData.txt
./neural-net trainingData.txt
```

If no file path argument is passed, `./neural-net` looks for `trainingData.txt` in the current directory. To save the output to `out.txt` while also viewing it in the terminal:

```bash
./neural-net trainingData.txt | tee out.txt
```
