#!/bin/bash

# Build script for Intelligent Sudoku Generator
# Usage: ./build.sh [debug|release|clean]

set -e  # Exit on any error

PROJECT_NAME="Intelligent Sudoku Generator"
TARGET="sudoku_generator"

echo "======================================"
echo "Building $PROJECT_NAME"
echo "======================================"

# Function to display help
show_help() {
    echo "Usage: $0 [OPTION]"
    echo ""
    echo "Build options:"
    echo "  debug     Build with debug symbols and minimal optimization"
    echo "  release   Build with full optimization (default)"
    echo "  clean     Clean all build artifacts"
    echo "  help      Show this help message"
    echo ""
    echo "Examples:"
    echo "  $0              # Build release version"
    echo "  $0 debug        # Build debug version"
    echo "  $0 clean        # Clean build files"
}

# Function to check dependencies
check_dependencies() {
    echo "Checking dependencies..."
    
    # Check for g++
    if ! command -v g++ &> /dev/null; then
        echo "Error: g++ compiler not found. Please install g++."
        exit 1
    fi
    
    # Check for make
    if ! command -v make &> /dev/null; then
        echo "Error: make not found. Please install make."
        exit 1
    fi
    
    echo "✓ All dependencies found"
}

# Function to clean build
clean_build() {
    echo "Cleaning build artifacts..."
    make clean
    echo "✓ Clean completed"
}

# Function to build debug version
build_debug() {
    echo "Building debug version..."
    check_dependencies
    make debug
    echo "✓ Debug build completed successfully"
    echo "Run with: ./$TARGET"
}

# Function to build release version
build_release() {
    echo "Building optimized release version..."
    check_dependencies
    make release
    echo "✓ Release build completed successfully"
    echo "Run with: ./$TARGET"
}

# Function to run tests (if available)
run_tests() {
    echo "Running basic functionality test..."
    if [ -f "./$TARGET" ]; then
        echo "✓ Executable exists and is ready to run"
        echo "To test manually, run: ./$TARGET"
    else
        echo "✗ Build failed - executable not found"
        exit 1
    fi
}

# Main execution logic
case "${1:-release}" in
    "debug")
        build_debug
        run_tests
        ;;
    "release")
        build_release
        run_tests
        ;;
    "clean")
        clean_build
        ;;
    "help"|"-h"|"--help")
        show_help
        ;;
    *)
        echo "Error: Unknown option '$1'"
        echo ""
        show_help
        exit 1
        ;;
esac

echo ""
echo "======================================"
echo "Build process completed successfully!"
echo "======================================"