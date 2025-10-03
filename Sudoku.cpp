#include "Sudoku.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <vector>
#include <random>

using namespace std;

// Global helper functions
int genRandNum(int maxLimit) {
    return rand() % maxLimit;
}

bool FindUnassignedLocation(int grid[9][9], int& row, int& col) {
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (grid[row][col] == UNASSIGNED)
                return true;
        }
    }
    return false;
}

bool UsedInRow(int grid[9][9], int row, int num) {
    for (int col = 0; col < 9; col++) {
        if (grid[row][col] == num)
            return true;
    }
    return false;
}

bool UsedInCol(int grid[9][9], int col, int num) {
    for (int row = 0; row < 9; row++) {
        if (grid[row][col] == num)
            return true;
    }
    return false;
}

bool UsedInBox(int grid[9][9], int boxStartRow, int boxStartCol, int num) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (grid[row + boxStartRow][col + boxStartCol] == num)
                return true;
        }
    }
    return false;
}

bool isSafe(int grid[9][9], int row, int col, int num) {
    return !UsedInRow(grid, row, num) && 
           !UsedInCol(grid, col, num) && 
           !UsedInBox(grid, row - row % 3, col - col % 3, num);
}

// Sudoku class implementation
Sudoku::Sudoku() {
    difficultyLevel = 0;
    grid_status = true;

    // Initialize random number generator
    random_device rd;
    mt19937 gen(rd());

    // Initialize grid positions for shuffling
    for (int i = 0; i < 81; i++) {
        gridPos[i] = i;
    }
    shuffle(gridPos, gridPos + 81, gen);

    // Initialize guess numbers
    for (int i = 0; i < 9; i++) {
        guessNum[i] = i + 1;
    }
    shuffle(guessNum, guessNum + 9, gen);

    // Initialize grid to empty
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            grid[i][j] = UNASSIGNED;
            solnGrid[i][j] = UNASSIGNED;
        }
    }
}

Sudoku::Sudoku(const string& grid_str, bool row_major) {
    grid_status = true;
    difficultyLevel = 0;

    if (grid_str.length() != 81) {
        grid_status = false;
        return;
    }

    // Initialize grid from string
    for (int i = 0; i < 81; ++i) {
        int curr_num = grid_str[i] - '0';
        if (!((curr_num == UNASSIGNED) || (curr_num > 0 && curr_num < 10))) {
            grid_status = false;
            return;
        }

        if (row_major) 
            grid[i / 9][i % 9] = curr_num;
        else 
            grid[i % 9][i / 9] = curr_num;
    }

    // Validate columns
    for (int col_num = 0; col_num < 9; ++col_num) {
        bool nums[10] = {false};
        for (int row_num = 0; row_num < 9; ++row_num) {
            int curr_num = grid[row_num][col_num];
            if (curr_num != UNASSIGNED && nums[curr_num]) {
                grid_status = false;
                return;
            }
            nums[curr_num] = true;
        }
    }

    // Validate rows
    for (int row_num = 0; row_num < 9; ++row_num) {
        bool nums[10] = {false};
        for (int col_num = 0; col_num < 9; ++col_num) {
            int curr_num = grid[row_num][col_num];
            if (curr_num != UNASSIGNED && nums[curr_num]) {
                grid_status = false;
                return;
            }
            nums[curr_num] = true;
        }
    }

    // Validate 3x3 blocks
    for (int block_num = 0; block_num < 9; ++block_num) {
        bool nums[10] = {false};
        for (int cell_num = 0; cell_num < 9; ++cell_num) {
            int curr_num = grid[((int)(block_num / 3)) * 3 + (cell_num / 3)]
                              [((int)(block_num % 3)) * 3 + (cell_num % 3)];
            if (curr_num != UNASSIGNED && nums[curr_num]) {
                grid_status = false;
                return;
            }
            nums[curr_num] = true;
        }
    }

    // Initialize guess numbers
    for (int i = 0; i < 9; i++) {
        guessNum[i] = i + 1;
    }
    
    random_device rd;
    mt19937 gen(rd());
    shuffle(guessNum, guessNum + 9, gen);
}

string Sudoku::getGrid() const {
    string s = "";
    for (int row_num = 0; row_num < 9; ++row_num) {
        for (int col_num = 0; col_num < 9; ++col_num) {
            s += to_string(grid[row_num][col_num]);
        }
    }
    return s;
}

void Sudoku::fillEmptyDiagonalBox(int idx) {
    int start = idx * 3;
    random_device rd;
    mt19937 gen(rd());
    shuffle(guessNum, guessNum + 9, gen);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            grid[start + i][start + j] = guessNum[i * 3 + j];
        }
    }
}

void Sudoku::createSeed() {
    fillEmptyDiagonalBox(0);
    fillEmptyDiagonalBox(1);
    fillEmptyDiagonalBox(2);

    solveGrid();

    // Save solution
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            solnGrid[i][j] = grid[i][j];
        }
    }
}

bool Sudoku::solveGrid() {
    int row, col;

    if (!FindUnassignedLocation(grid, row, col))
        return true;

    for (int num = 0; num < 9; num++) {
        if (isSafe(grid, row, col, guessNum[num])) {
            grid[row][col] = guessNum[num];

            if (solveGrid())
                return true;

            grid[row][col] = UNASSIGNED;
        }
    }
    return false;
}

void Sudoku::countSoln(int& number) {
    int row, col;

    if (!FindUnassignedLocation(grid, row, col)) {
        number++;
        return;
    }

    for (int i = 0; i < 9 && number < 2; i++) {
        if (isSafe(grid, row, col, guessNum[i])) {
            grid[row][col] = guessNum[i];
            countSoln(number);
        }
        grid[row][col] = UNASSIGNED;
    }
}

void Sudoku::genPuzzle() {
    for (int i = 0; i < 81; i++) {
        int x = gridPos[i] / 9;
        int y = gridPos[i] % 9;
        int temp = grid[x][y];
        grid[x][y] = UNASSIGNED;

        int check = 0;
        countSoln(check);
        if (check != 1) {
            grid[x][y] = temp;
        }
    }
}

void Sudoku::printGrid() const {
    cout << "\n+-------+-------+-------+\n";
    for (int i = 0; i < 9; i++) {
        cout << "| ";
        for (int j = 0; j < 9; j++) {
            if (grid[i][j] == 0)
                cout << ". ";
            else
                cout << grid[i][j] << " ";
            
            if ((j + 1) % 3 == 0)
                cout << "| ";
        }
        cout << "\n";
        if ((i + 1) % 3 == 0)
            cout << "+-------+-------+-------+\n";
    }
    cout << "Difficulty Level (0 being easiest): " << difficultyLevel << "\n";
}

int Sudoku::branchDifficultyScore() {
    int emptyPositions = -1;
    int tempGrid[9][9];
    int sum = 0;

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            tempGrid[i][j] = grid[i][j];
        }
    }

    while (emptyPositions != 0) {
        vector<vector<int>> empty;

        for (int i = 0; i < 81; i++) {
            if (tempGrid[i / 9][i % 9] == 0) {
                vector<int> temp;
                temp.push_back(i);

                for (int num = 1; num <= 9; num++) {
                    if (isSafe(tempGrid, i / 9, i % 9, num)) {
                        temp.push_back(num);
                    }
                }
                empty.push_back(temp);
            }
        }

        if (empty.size() == 0) {
            return sum;
        }

        int minIndex = 0;
        for (size_t i = 0; i < empty.size(); i++) {
            if (empty[i].size() < empty[minIndex].size())
                minIndex = i;
        }

        int branchFactor = empty[minIndex].size();
        int rowIndex = empty[minIndex][0] / 9;
        int colIndex = empty[minIndex][0] % 9;

        tempGrid[rowIndex][colIndex] = solnGrid[rowIndex][colIndex];
        sum += ((branchFactor - 2) * (branchFactor - 2));

        emptyPositions = empty.size() - 1;
    }

    return sum;
}

void Sudoku::calculateDifficulty() {
    int B = branchDifficultyScore();
    int emptyCells = 0;

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (grid[i][j] == 0)
                emptyCells++;
        }
    }

    difficultyLevel = B * 100 + emptyCells;
}

bool Sudoku::verifyGridStatus() const {
    return grid_status;
}

void Sudoku::printSVG(const string&) const {
    ofstream outFile("puzzle.svg");
    
    // SVG header
    outFile << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    outFile << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"500\" height=\"550\">\n";
    outFile << "<rect width=\"450\" height=\"450\" x=\"25\" y=\"25\" stroke=\"black\" stroke-width=\"3\" fill=\"white\"/>\n";
    
    // Grid lines
    for (int i = 1; i < 9; i++) {
        int thickness = (i % 3 == 0) ? 2 : 1;
        outFile << "<line x1=\"" << (25 + i * 50) << "\" y1=\"25\" x2=\"" << (25 + i * 50) 
                << "\" y2=\"475\" stroke=\"black\" stroke-width=\"" << thickness << "\"/>\n";
        outFile << "<line x1=\"25\" y1=\"" << (25 + i * 50) << "\" x2=\"475\" y2=\"" 
                << (25 + i * 50) << "\" stroke=\"black\" stroke-width=\"" << thickness << "\"/>\n";
    }

    // Numbers
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (grid[i][j] != 0) {
                int x = 50 * j + 41;
                int y = 50 * i + 55;
                outFile << "<text x=\"" << x << "\" y=\"" << y 
                        << "\" text-anchor=\"middle\" font-family=\"Arial\" font-size=\"30\" font-weight=\"bold\">"
                        << grid[i][j] << "</text>\n";
            }
        }
    }

    outFile << "<text x=\"25\" y=\"520\" font-family=\"Arial\" font-size=\"16\" font-weight=\"bold\">"
            << "Difficulty Level (0 being easiest): " << difficultyLevel << "</text>\n";
    outFile << "</svg>\n";
    
    outFile.close();
}