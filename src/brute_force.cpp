// Original code taken from https://www.geeksforgeeks.org/dsa/sudoku-backtracking-7/
// Code modified by Harrison Allen to fit CSC 2400 project requirements

#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>
#include <ctime>
#include <bits/stdc++.h>
using namespace std;
using namespace std::chrono;

int COUNTER = 0;

// Function to check if it is safe to place num at mat[row][col]
bool isSafe(vector<vector<int>> &mat, int row, int col, int num, int size) {

    // Check if num exist in the row
    for (int x = 0; x <= (size - 1); x++)
        if (mat[row][x] == num)
            return false;

    // Check if num exist in the col
    for (int x = 0; x <= (size - 1); x++)
        if (mat[x][col] == num)
            return false;

    // Check if num exist in the 3x3 sub-matrix
    int startRow = row - (row % int(sqrt(size))), startCol = col - (col % int(sqrt(size)));

    for (int i = 0; i < int(sqrt(size)); i++)
        for (int j = 0; j < int(sqrt(size)); j++)
            if (mat[i + startRow][j + startCol] == num)
                return false;

    return true;
}

// Function to solve the Sudoku problem
bool solveSudokuRec(vector<vector<int>> &mat, int row, int col, int size, time_t timer1) {
    time_t timer2;
    time(&timer2);
    COUNTER += 1;

    if (difftime(timer2, timer1) >= 120) {
        return false;
    }
     
    
    int n = mat.size();

    // base case: Reached nth column of last row
    if (row == n - 1 && col == n) {
        return true;
    }

    // If last column of the row go to next row
    if (col == n) {
        row++;
        col = 0;
    }

    // If cell is already occupied then move forward
    if (mat[row][col] != 0)
        return solveSudokuRec(mat, row, col + 1, size, timer1);

    for (int num = 1; num <= n; num++) {

        // If it is safe to place num at current position
        if (isSafe(mat, row, col, num, size)) {
            mat[row][col] = num;
            if (solveSudokuRec(mat, row, col + 1, size, timer1)) {
                return true;
            }
            mat[row][col] = 0;
        }
    }
    
  	return false;
}

void solveSudoku(vector<vector<int>> &mat, int size, time_t timer1) {
    solveSudokuRec(mat, 0, 0, size, timer1);
}

int main() {
    
    cout << "Which grid do you wish to test?" << endl << endl;
    cout << "1. 9x9 Easy\n2. 9x9 Medium\n3. 9x9 Hard\n4. 16x16 Easy\n5. 16x16 Medium\n6. 16x16 Hard\n7. 25x25\n8. Quit" << endl;
    cout << "Choice: ";
    int input;
    cin >> input;
    vector<int> choices = {1, 2, 3, 4, 5, 6, 7, 8};

    int valid = count(choices.begin(), choices.end(), input);

    while (valid == 0) {
        cout << "Invalid input. Please enter 1-8" << endl;
        cout << "Choice: ";
        cin >> input;
        valid = count(choices.begin(), choices.end(), input);
    }
    

    while (input != 8) {
        vector<vector<int>> mat;
        if (input == 1) {
            mat = {
                {0, 0, 5, 0, 4, 7, 0, 0, 1},
                {7, 0, 0, 0, 0, 0, 0, 5, 6},
                {3, 4, 1, 0, 6, 0, 9, 0, 2},
                {5, 0, 3, 0, 2, 4, 0, 0, 0},
                {0, 1, 9, 6, 3, 0, 7, 2, 8},
                {0, 0, 8, 0, 0, 0, 0, 0, 0},
                {0, 0, 0, 0, 8, 2, 5, 0, 0},
                {1, 2, 7, 4, 0, 9, 0, 0, 3},
                {0, 5, 0, 0, 1, 0, 0, 0, 0}
            };
        } else if (input == 2) {
            mat = {
                {0, 0, 6, 0, 2, 0, 9, 0, 0},
                {7, 1, 0, 0, 0, 3, 0, 2, 0},
                {4, 0, 0, 9, 1, 0, 6, 0, 7},
                {0, 9, 0, 0, 0, 0, 5, 0, 0},
                {0, 2, 0, 1, 0, 0, 8, 4, 0},
                {0, 0, 4, 5, 0, 8, 0, 0, 0},
                {0, 0, 8, 6, 0, 0, 0, 0, 2},
                {0, 4, 5, 3, 0, 0, 0, 0, 0},
                {0, 0, 0, 0, 8, 0, 1, 0, 4}
            };
        } else if (input == 3) {
            mat = {
                {5, 1, 0, 0, 0, 0, 4, 0, 0},
                {0, 0, 0, 8, 3, 0, 0, 0, 0},
                {4, 6, 0, 2, 0, 0, 0, 7, 0},
                {7, 0, 0, 0, 0, 0, 0, 9, 0},
                {8, 0, 0, 0, 0, 3, 0, 2, 1},
                {0, 0, 0, 0, 0, 6, 0, 0, 0},
                {1, 5, 0, 0, 0, 0, 6, 0, 0},
                {0, 0, 0, 0, 0, 9, 2, 8, 7},
                {9, 0, 0, 0, 0, 0, 0, 0, 0}
            };
        } else if (input == 4) {
            mat = {
                {0, 11, 1, 0, 0, 2, 0, 13, 6, 14, 0, 0, 5, 0, 10, 0},
                {6, 0, 10, 0, 0, 0, 0, 0, 0, 8, 7, 12, 0, 0, 0, 0},
                {0, 16, 0, 9, 6, 15, 12, 0, 0, 1, 5, 0, 7, 0, 11, 8},
                {0, 0, 2, 0, 7, 14, 1, 0, 0, 16, 10, 0, 12, 13, 0, 3},
                {15, 5, 16, 0, 8, 0, 0, 0, 3, 9, 2, 0, 11, 10, 0, 4},
                {13, 7, 0, 2, 15, 0, 3, 0, 1, 12, 11, 10, 14, 0, 8, 5},
                {0, 0, 8, 0, 2, 11, 0, 0, 0, 0, 0, 14, 0, 9, 0, 0},
                {0, 14, 0, 12, 0, 10, 0, 0, 0, 13, 6, 0, 0, 3, 0, 0},
                {5, 8, 6, 0, 0, 12, 0, 7, 0, 0, 16, 0, 4, 2, 0, 0},
                {0, 12, 7, 3, 11, 4, 0, 0, 5, 0, 14, 1, 0, 15, 16, 10},
                {2, 1, 0, 0, 0, 3, 0, 0, 4, 6, 0, 15, 8, 5, 0, 11},
                {0, 0, 0, 0, 14, 0, 0, 0, 9, 7, 8, 11, 0, 0, 0, 0},
                {0, 10, 3, 15, 0, 6, 16, 14, 7, 11, 0, 5, 2, 8, 4, 0},
                {0, 6, 5, 0, 3, 0, 0, 11, 0, 10, 9, 0, 0, 12, 0, 15},
                {16, 0, 0, 13, 0, 0, 9, 5, 12, 15, 0, 0, 0, 0, 14, 1},
                {14, 0, 12, 8, 13, 0, 0, 15, 16, 4, 0, 0, 3, 0, 0, 6}
            };
        } else if (input == 5) {
            mat = {
                {0, 0, 6, 9, 0, 0, 16, 0, 0, 11, 2, 0, 0, 0, 0, 0},
                {4, 15, 3, 0, 12, 11, 0, 9, 0, 6, 0, 7, 16, 1, 0, 0},
                {11, 0, 12, 0, 0, 8, 0, 0, 9, 0, 15, 3, 0, 4, 6, 0},
                {0, 14, 5, 0, 13, 2, 3, 6, 8, 0, 0, 0, 9, 11, 15, 12},
                {7, 13, 0, 0, 0, 3, 15, 5, 11, 0, 8, 0, 0, 0, 2, 4},
                {0, 12, 9, 0, 1, 14, 4, 10, 0, 0, 7, 16, 0, 0, 13, 11},
                {3, 0, 10, 5, 0, 0, 0, 0, 4, 14, 0, 0, 8, 16, 0, 1},
                {0, 0, 4, 0, 16, 7, 0, 8, 0, 0, 0, 9, 3, 0, 10, 0},
                {14, 0, 8, 10, 3, 4, 0, 2, 16, 0, 0, 0, 1, 0, 0, 0},
                {0, 0, 7, 13, 0, 0, 0, 0, 10, 0, 12, 0, 0, 2, 0, 0},
                {2, 0, 11, 0, 10, 0, 1, 0, 6, 9, 13, 8, 0, 15, 0, 14},
                {5, 3, 16, 0, 0, 0, 6, 0, 0, 7, 1, 4, 13, 8, 0, 0},
                {16, 6, 2, 4, 9, 0, 0, 13, 0, 0, 0, 11, 0, 0, 1, 0},
                {12, 0, 1, 3, 15, 0, 0, 0, 14, 0, 10, 0, 0, 13, 0, 0},
                {10, 5, 0, 0, 0, 0, 0, 0, 1, 12, 9, 0, 2, 7, 0, 0},
                {9, 0, 0, 14, 0, 1, 0, 3, 0, 0, 16, 6, 0, 10, 11, 0}
            };
        } else if (input == 6) {
            mat = {
                {13, 0, 8, 5, 0, 3, 12, 16, 9, 1, 0, 0, 4, 6, 0, 2},
                {10, 0, 0, 6, 15, 0, 2, 0, 5, 13, 11, 0, 1, 3, 0, 9},
                {2, 0, 0, 0, 0, 1, 0, 0, 3, 0, 0, 0, 0, 0, 13, 0},
                {15, 0, 11, 0, 13, 0, 0, 9, 0, 0, 0, 6, 16, 10, 7, 0},
                {0, 0, 2, 11, 8, 0, 10, 0, 0, 12, 0, 0, 13, 16, 14, 0},
                {7, 6, 3, 0, 12, 2, 1, 0, 0, 0, 4, 14, 0, 15, 0, 0},
                {0, 10, 0, 14, 0, 0, 0, 0, 8, 0, 0, 0, 0, 12, 0, 0},
                {0, 13, 15, 0, 14, 0, 0, 0, 0, 0, 0, 11, 0, 0, 0, 0},
                {0, 12, 0, 15, 0, 6, 0, 0, 0, 4, 3, 9, 0, 11, 0, 0},
                {0, 3, 0, 0, 0, 0, 5, 0, 0, 0, 6, 0, 0, 0, 15, 0},
                {11, 2, 0, 4, 0, 0, 0, 10, 0, 7, 5, 12, 9, 0, 0, 16},
                {0, 0, 0, 0, 2, 0, 3, 15, 0, 8, 10, 13, 12, 0, 4, 0},
                {6, 5, 4, 0, 0, 10, 0, 1, 0, 0, 14, 0, 0, 0, 8, 0},
                {9, 0, 16, 0, 5, 0, 14, 0, 7, 0, 0, 10, 0, 13, 6, 0},
                {14, 0, 0, 10, 3, 0, 8, 4, 0, 6, 0, 0, 7, 0, 0, 0},
                {3, 0, 0, 0, 0, 16, 0, 11, 4, 2, 12, 0, 0, 1, 0, 0}
            };
        } else if (input == 7) {
            mat = {
                {0, 0, 0, 0, 3, 0, 0, 19, 0, 0, 0, 0, 0, 13, 0, 24, 20, 2, 22, 0, 0, 0, 8, 6, 0},
                {0, 15, 0, 0, 0, 5, 4, 0, 0, 8, 0, 6, 19, 0, 0, 23, 9, 0, 0, 0, 24, 14, 0, 25, 17},
                {22, 0, 0, 20, 0, 9, 2, 18, 15, 3, 0, 11, 23, 0, 10, 21, 0, 0, 17, 14, 0, 13, 7, 0, 0},
                {8, 0, 6, 4, 9, 0, 0, 0, 24, 0, 0, 0, 3, 15, 0, 0, 0, 11, 18, 25, 23, 0, 21, 10, 0},
                {17, 24, 14, 5, 7, 11, 0, 0, 0, 22, 12, 0, 0, 21, 4, 0, 0, 10, 0, 13, 9, 2, 3, 20, 16},
                {0, 0, 0, 0, 0, 0, 0, 0, 9, 25, 0, 0, 0, 0, 0, 20, 0, 0, 0, 5, 0, 0, 0, 13, 0},
                {0, 0, 21, 7, 19, 18, 0, 0, 0, 6, 11, 10, 24, 25, 9, 8, 17, 0, 0, 16, 20, 12, 0, 15, 0},
                {0, 0, 0, 0, 23, 0, 14, 0, 0, 13, 0, 1, 6, 2, 17, 0, 22, 0, 0, 19, 0, 11, 5, 0, 0},
                {0, 9, 0, 14, 0, 0, 3, 0, 16, 19, 0, 0, 15, 0, 12, 4, 6, 0, 2, 11, 0, 10, 24, 8, 23},
                {0, 16, 0, 0, 2, 24, 11, 17, 22, 12, 0, 0, 20, 14, 7, 0, 3, 25, 21, 0, 0, 0, 1, 0, 6},
                {0, 0, 23, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 21, 0, 16, 0, 7, 18, 0, 0, 0, 0, 0},
                {0, 0, 0, 2, 8, 0, 20, 0, 25, 0, 0, 22, 13, 0, 11, 0, 4, 9, 0, 12, 21, 0, 0, 3, 18},
                {0, 0, 18, 0, 22, 0, 15, 0, 14, 23, 0, 25, 16, 0, 0, 2, 0, 0, 11, 1, 0, 7, 0, 17, 0},
                {19, 10, 11, 0, 24, 21, 9, 0, 0, 18, 0, 0, 0, 1, 0, 0, 23, 0, 0, 0, 4, 25, 13, 22, 20},
                {0, 0, 0, 0, 5, 0, 24, 0, 3, 0, 0, 17, 14, 0, 6, 0, 19, 0, 0, 0, 15, 0, 2, 1, 0},
                {4, 0, 19, 0, 0, 23, 0, 0, 1, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 21, 0, 0, 0},
                {21, 17, 0, 0, 18, 2, 0, 14, 12, 0, 6, 24, 10, 4, 1, 0, 11, 0, 0, 7, 13, 15, 20, 0, 0},
                {12, 22, 7, 15, 0, 0, 8, 0, 20, 10, 0, 19, 25, 3, 0, 0, 2, 16, 23, 21, 0, 24, 0, 0, 1},
                {10, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 14, 0, 0, 0, 12, 0, 0, 20, 6, 5, 3, 0, 0, 9},
                {5, 2, 0, 6, 0, 0, 0, 0, 0, 0, 7, 0, 0, 9, 20, 1, 14, 0, 0, 15, 22, 0, 10, 23, 0},
                {0, 0, 22, 17, 10, 0, 12, 5, 0, 0, 0, 0, 9, 20, 25, 0, 0, 4, 14, 24, 6, 0, 16, 19, 21},
                {0, 3, 0, 0, 0, 0, 17, 7, 0, 0, 0, 0, 4, 10, 0, 0, 21, 0, 1, 0, 0, 0, 0, 0, 0},
                {0, 0, 0, 8, 0, 16, 25, 0, 0, 20, 13, 7, 0, 11, 19, 18, 0, 0, 3, 0, 0, 4, 23, 24, 0},
                {6, 23, 2, 1, 0, 0, 0, 15, 19, 0, 0, 0, 22, 17, 0, 0, 10, 13, 25, 0, 0, 5, 18, 12, 0},
                {0, 0, 13, 25, 0, 0, 23, 0, 0, 0, 14, 0, 0, 6, 0, 16, 0, 0, 19, 20, 0, 0, 15, 0, 0}
            };
        }

        
        int size = mat.size();
        cout << "Solving size " << size << " sudoku grid..." << endl;

        time_t timer1;
        time(&timer1);
        auto start = high_resolution_clock::now();
        solveSudoku(mat, size, timer1);
        auto stop = high_resolution_clock::now();

        bool success = true;

        for (int i = 0; i < mat.size(); i++) {
            for (int j = 0; j < mat.size(); j++) {
                if (mat[i][j] == 0) {
                    success = false;
                }
            }
        }
        
        if (success) {
            for (int i = 0; i < mat.size(); i++) {
                for (int j = 0; j < mat.size(); j++)
                    cout << mat[i][j] << " ";
                cout << endl;
            }
            auto duration = duration_cast<microseconds>(stop - start);
            cout << endl << "Solve Time: " << duration.count() << " microseconds." << endl;
        } else {
            cout << "Brute Force Algorithm was unable to solve size " << size << " grid in under 2 minutes." << endl;
        }

        cout << "Number of Iterations: " << COUNTER << endl;
        COUNTER = 0;

        cout << endl;

        cout << "Which grid do you wish to test?" << endl << endl;
        cout << "1. 9x9 Easy\n2. 9x9 Medium\n3. 9x9 Hard\n4. 16x16 Easy\n5. 16x16 Medium\n6. 16x16 Hard\n7. 25x25\n8. Quit" << endl;
        cout << "Choice: ";
        cin >> input;

        int valid = count(choices.begin(), choices.end(), input);

        while (valid < 0) {
            cout << "Invalid input. Please enter 1-8" << endl;
            cout << "Choice: ";
            cin >> input;
            valid = count(choices.begin(), choices.end(), input);
        }

    }

    cout << endl << "Goodbye!" << endl;
    return 0;
}