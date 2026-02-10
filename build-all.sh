#!/bin/bash

set -e

echo "Echo VST3 Plugin Build Script"
echo "============================="
echo ""

check_command() {
    if ! command -v $1 &> /dev/null; then
        echo "ERROR: $1 is not installed"
        return 1
    fi
}

echo "Checking dependencies..."
check_command git
if ! check_command cmake; then
    echo ""
    echo "CMake is required. Please install it first:"
    echo "  Ubuntu/Debian: sudo apt-get install cmake"
    echo "  macOS: brew install cmake"
    echo "  Windows: https://cmake.org/download/"
    exit 1
fi

echo "✓ All dependencies found"
echo ""

if [ ! -d "vst3sdk" ]; then
    echo "Downloading VST3 SDK..."
    git clone --depth 1 https://github.com/steinbergmedia/vst3sdk.git
    cd vst3sdk
    echo "Initializing submodules..."
    git submodule update --init --recursive
    cd ..
else
    echo "✓ VST3 SDK already present"
fi

echo ""
echo "CMake configuration..."
rm -rf build
mkdir build
cd build

OS=$(uname -s)

if [ "$OS" == "Darwin" ]; then
    echo "Building for macOS..."
    cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_DEPLOYMENT_TARGET=10.13 ..
elif [ "$OS" == "Linux" ]; then
    echo "Building for Linux..."
    cmake -DCMAKE_BUILD_TYPE=Release ..
else
    echo "Building for Windows..."
    cmake -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release ..
fi

echo ""
echo "Compiling (this may take a few minutes)..."
cmake --build . --config Release --parallel $(nproc 2>/dev/null || echo 4)

echo ""
echo "================================================"
echo "Build Complete!"
echo "================================================"
echo ""
echo "Plugin location:"

if [ "$OS" == "Darwin" ]; then
    echo "  $(find . -name "echovy3.vst3" -type d | head -1)"
elif [ "$OS" == "Linux" ]; then
    echo "  $(find . -name "*.so" -path "*/echovy3/*" | head -1)"
else
    echo "  $(find . -name "echovy3.dll" | head -1)"
fi

echo ""
echo "To install the plugin:"
if [ "$OS" == "Darwin" ]; then
    echo "  cp -r build/echovy3/Release/echovy3.vst3 ~/Library/Audio/Plug-Ins/VST3/"
elif [ "$OS" == "Linux" ]; then
    echo "  mkdir -p ~/.vst3"
    echo "  cp build/echovy3/echovy3.so ~/.vst3/"
fi
