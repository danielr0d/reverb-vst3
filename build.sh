#!/bin/bash

set -e

echo "Echo VST3 Plugin Setup"
echo "===================="

if [ ! -d "vst3sdk" ]; then
    echo "Downloading VST3 SDK..."
    git clone --depth 1 https://github.com/steinbergmedia/vst3sdk.git
    cd vst3sdk
    git submodule update --init --recursive
    cd ..
else
    echo "VST3 SDK already present"
fi

echo "Creating build directory..."
mkdir -p build
cd build

if [ "$(uname)" == "Darwin" ]; then
    echo "Building for macOS..."
    cmake -DCMAKE_BUILD_TYPE=Release ..
elif [ "$(uname)" == "Linux" ]; then
    echo "Building for Linux..."
    cmake -DCMAKE_BUILD_TYPE=Release ..
else
    echo "Building for Windows..."
    cmake -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release ..
fi

echo "Compiling..."
cmake --build . --config Release

echo "Build complete!"
echo ""
echo "Plugin file location:"
if [ "$(uname)" == "Darwin" ]; then
    find . -name "*.vst3" -type d
elif [ "$(uname)" == "Linux" ]; then
    find . -name "*.so" -o -name "*.vst3"
else
    find . -name "*.vst3" -o -name "*.dll"
fi
