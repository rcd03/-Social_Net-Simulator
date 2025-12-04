#!/bin/bash

echo "========================================"
echo "    C++ Program Compiler and Runner"
echo "========================================"
echo

# Check if g++ is available
if ! command -v g++ &> /dev/null; then
    echo "Error: g++ compiler not found!"
    echo "Please install g++ using your package manager:"
    echo "  Ubuntu/Debian: sudo apt install g++"
    echo "  CentOS/RHEL:   sudo yum install gcc-c++"
    echo "  macOS:         xcode-select --install"
    read -p "Press Enter to continue..."
    exit 1
fi

echo "Compiling main.cpp..."
echo

# Compile the program with debugging information and all warnings
g++ -Wall -Wextra -std=c++17 -g -o main main.cpp

# Check if compilation was successful
if [ $? -ne 0 ]; then
    echo
    echo "*** COMPILATION FAILED ***"
    echo "Please fix the errors above and try again."
    read -p "Press Enter to continue..."
    exit 1
fi

echo "Compilation successful!"
echo
echo "========================================"
echo "           Running Program"
echo "========================================"
echo

# Run the compiled program
./main

echo
echo "========================================"
echo "         Program Execution Complete"
echo "========================================"
read -p "Press Enter to continue..."