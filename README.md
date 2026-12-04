# Kalman

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![Python](https://img.shields.io/badge/python-3.12.%2B-blue)
![nanobind](https://img.shields.io/badge/bindings-nanobind-orange)

<p align="center">
    <img src="docs/images/kalman_filter.svg" width="49%" alt="Position tracking">
    <img src="docs/images/kalman_filter_error.svg" width="49%" alt="Running RMSE">
</p>

## Compiling

When cloning this repository, set the `--recursive` flag to include submodule dependencies.

This project uses CMake to compile its binary. Ensure `cmake >= 3.23` is available on your machine prior to attempting compilation. Refer to the [CMake Documentation](https://cmake.org/cmake/help/latest/guide/tutorial/Before%20You%20Begin.html#getting-cmake) for installation guidance.

Run the following commands from the project root to compile and run the program in linux:

```
cmake -S . -B build
cmake --build build
```

This will create an output binary `kalman` in the directory `build` which can be run using the command `./build/kalman` or changing directories into `build` and running the binary directly as `./kalman`
In its current state, this will loop through 501 iterations of stepping through simulated measurement data, printing the noisy position measurement along with the "actual" values, and then printing the filtered calculations (which should be more accurate than the noisy measurements).

## Usage

Currently, the project uses nanobind to provide an interface for running the simulation and filter in python. The purpose is to provide an early stage plot of the filter before a proper front end is implemented.

**Before you run:**
Ensure the following are setup on your machine:
- C++17 compiler
- Cmake
- Python >= 3.12
- Poetry

To build for a python run, change directories to `${PROJECT_ROOT}/src/pyplotting` and run the following:

```
poetry install
```

After running this, use poetry to run the python script:
```
poetry run python src/pyplotting/__init__.py
```

## Runtime Flags

* --version, -V: Display the version of the current binary

## Simulator

The simulator class exists to provide pseudo-random data to the kalman filter. This class acts as a measurement tool that would gather real data and supply it to the filter.
The simulator uses random's std::mt19937 to generate a pseudo-random value, and then std::normal_distribution turns this values into Gaussian noise according to the normal distribution, as a Kalman filter would expect.

std::random_device exists to generate a random seed each run so that no two runs are the same. In any case, this value exists in the constructor for testing purposes. Repeating the same seed multiple times can allow for confirming fixes/changes to the Kalman filter have worked with the same data. Down the line, this could potentially open the door to visualizing how changing variances affects the filter's results compared to the actual position of the measured object.

## Kalman Filter

The `KalmanFilter` class exists to serve as the filter for the measured data. The current implementation works for simple, linear 2D position measurements (retrieved from the `Simluator` class steps).

A public getter exists to retrieve the system model's position and velocity vector at any point. After the filter's `predictState` and `updateSystem` functions are called, the filter has effectively produced its final values by combining its own predicted state with the latest measurement (passed to `updateSystem`).

## Dependencies

The current implementation uses the eigen library, stored as a submodule in the 'deps' folder. Since this only depends on the standard library and is all header files, compilation only needs to include the eigen folder to succeed.
Because Eigen is stored as a submodule, ensure this repository is cloned with the `--recursive` flag to include the submodule prior to compilation.
