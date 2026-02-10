#!/bin/bash

echo "Welcome to Echo VST3 Plugin Setup"
echo "=================================="
echo ""

check_and_install() {
    local tool=$1
    local install_cmd=$2
    
    if command -v $tool &> /dev/null; then
        echo "✓ $tool found"
        return 0
    else
        echo "✗ $tool not found"
        echo "  Install with: $install_cmd"
        return 1
    fi
}

echo "Checking system requirements..."
echo ""

OS=$(uname -s)

if [ "$OS" == "Darwin" ]; then
    echo "Detected: macOS"
    echo ""
    check_and_install "git" "brew install git" || MISSING=1
    check_and_install "cmake" "brew install cmake" || MISSING=1
    check_and_install "clang++" "Install Xcode Command Line Tools: xcode-select --install" || MISSING=1
elif [ "$OS" == "Linux" ]; then
    echo "Detected: Linux"
    echo ""
    check_and_install "git" "sudo apt-get install git" || MISSING=1
    check_and_install "cmake" "sudo apt-get install cmake" || MISSING=1
    check_and_install "g++" "sudo apt-get install build-essential" || MISSING=1
fi

echo ""

if [ "$MISSING" == "1" ]; then
    echo "Some requirements are missing. Please install them and try again."
    exit 1
else
    echo "All requirements met!"
    echo ""
    echo "Next steps:"
    echo "  1. chmod +x build-all.sh"
    echo "  2. ./build-all.sh"
    echo ""
    echo "The plugin will be compiled to: build/echovy3/"
fi
