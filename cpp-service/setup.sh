#!/bin/bash

# C++ Offer Generator Setup Script for macOS/Linux

echo "Setting up C++ Offer Generator..."

# Check if CMake is installed
if ! command -v cmake &> /dev/null; then
    echo "CMake is required but not installed."
    echo "On macOS: brew install cmake"
    echo "On Ubuntu/Debian: sudo apt-get install cmake"
    echo "Please install CMake and run this script again."
    exit 1
fi

# Check for compiler
if ! command -v g++ &> /dev/null && ! command -v clang++ &> /dev/null; then
    echo "C++ compiler (g++ or clang++) is required but not found."
    echo "On macOS: xcode-select --install"
    echo "On Ubuntu/Debian: sudo apt-get install build-essential"
    echo "Please install a C++ compiler and run this script again."
    exit 1
fi

# Create external directory for dependencies
mkdir -p external

# Create build directory
mkdir -p build

echo "Dependencies will be automatically downloaded by CMake."
echo "Setup complete! Now run:"
echo "  cd build"
echo "  cmake .."
echo "  make"
echo ""
echo "Then run the service with:"
echo "  ./OfferGenerator"
