# Usage

Build
```cpp
mkdir build && cd build
cmake ..
make
```

Run
```cpp
// Instantiate the engine
PortfolioRebalancer algo;

// Define your target risk profile
double targetDuration = 5.5;
std::map<std::string, double> targetSectors = {{"Treasury", 0.6}, {"Corp", 0.4}};

// Generate the order list
auto orders = algo.proposeOrderList(marketUniverse, targetSectors, targetDuration);
```