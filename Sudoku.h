#ifndef SUDOKU_H
#define SUDOKU_H

#include <string>
#include <vector>

#define UNASSIGNED 0

class Sudoku {
private:
    int grid[9][9];
    int solnGrid[9][9];
    int guessNum[9];
    int gridPos[81];
    int difficultyLevel;
    bool grid_status;

    // Private helper methods
    void fillEmptyDiagonalBox(int idx);
    int branchDifficultyScore();

public:
    // Constructors
    Sudoku();
    Sudoku(const std::string& grid_str, bool row_major = true);
    
    // Destructor
    ~Sudoku() = default;

    // Core functionality
    void createSeed();
    bool solveGrid();
    void genPuzzle();
    void calculateDifficulty();
    
    // Utility methods
    std::string getGrid() const;
    void printGrid() const;
    void printSVG(const std::string& path = "") const;
    bool verifyGridStatus() const;
    
    // Getters
    int getDifficultyLevel() const { return difficultyLevel; }
    bool isValidGrid() const { return grid_status; }
    
    // Solution counting for unique puzzle validation
    void countSoln(int& number);
};

// Global helper functions
int genRandNum(int maxLimit);
bool FindUnassignedLocation(int grid[9][9], int& row, int& col);
bool UsedInRow(int grid[9][9], int row, int num);
bool UsedInCol(int grid[9][9], int col, int num);
bool UsedInBox(int grid[9][9], int boxStartRow, int boxStartCol, int num);
bool isSafe(int grid[9][9], int row, int col, int num);

#endif // SUDOKU_H