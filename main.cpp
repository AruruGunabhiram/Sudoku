#include "Sudoku.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <memory>

using namespace std;

void displayMenu() {
    cout << "\n=== Intelligent Sudoku Generator ===" << endl;
    cout << "1. Generate new puzzle" << endl;
    cout << "2. Solve existing puzzle" << endl;
    cout << "3. Validate puzzle from string" << endl;
    cout << "4. Export to SVG" << endl;
    cout << "5. Exit" << endl;
    cout << "Choose an option (1-5): ";
}

void generateNewPuzzle() {
    cout << "\nGenerating new Sudoku puzzle..." << endl;
    
    auto puzzle = make_unique<Sudoku>();
    puzzle->createSeed();
    puzzle->genPuzzle();
    puzzle->calculateDifficulty();
    
    cout << "\nGenerated Puzzle:" << endl;
    puzzle->printGrid();
    
    char choice;
    cout << "\nExport to SVG? (y/n): ";
    cin >> choice;
    
    if (choice == 'y' || choice == 'Y') {
        puzzle->printSVG();
        cout << "Puzzle exported to 'puzzle.svg'" << endl;
    }
}

void solvePuzzle() {
    cout << "\nEnter 81-character string (0 for empty cells): ";
    string puzzleString;
    cin >> puzzleString;
    
    auto puzzle = make_unique<Sudoku>(puzzleString);
    
    if (!puzzle->verifyGridStatus()) {
        cout << "Invalid puzzle format or unsolvable puzzle!" << endl;
        return;
    }
    
    cout << "\nOriginal puzzle:" << endl;
    puzzle->printGrid();
    
    if (puzzle->solveGrid()) {
        cout << "\nSolved puzzle:" << endl;
        puzzle->printGrid();
    } else {
        cout << "No solution exists for this puzzle!" << endl;
    }
}

void validatePuzzle() {
    cout << "\nEnter 81-character string to validate: ";
    string puzzleString;
    cin >> puzzleString;
    
    auto puzzle = make_unique<Sudoku>(puzzleString);
    
    if (puzzle->verifyGridStatus()) {
        cout << "Valid puzzle format!" << endl;
        puzzle->printGrid();
    } else {
        cout << "Invalid puzzle format!" << endl;
    }
}

void exportCurrentPuzzle(Sudoku* puzzle) {
    if (puzzle) {
        puzzle->printSVG();
        cout << "Current puzzle exported to 'puzzle.svg'" << endl;
    } else {
        cout << "No puzzle loaded. Generate a puzzle first." << endl;
    }
}

int main() {
    srand(time(NULL));
    
    cout << "Welcome to Intelligent Sudoku Generator!" << endl;
    cout << "Created with advanced algorithms for unique puzzle generation." << endl;
    
    int choice;
    unique_ptr<Sudoku> currentPuzzle = nullptr;
    
    do {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                generateNewPuzzle();
                break;
                
            case 2:
                solvePuzzle();
                break;
                
            case 3:
                validatePuzzle();
                break;
                
            case 4:
                if (currentPuzzle) {
                    exportCurrentPuzzle(currentPuzzle.get());
                } else {
                    cout << "No puzzle loaded. Generate a puzzle first." << endl;
                }
                break;
                
            case 5:
                cout << "Thank you for using Intelligent Sudoku Generator!" << endl;
                break;
                
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
        
    } while (choice != 5);
    
    return 0;
}