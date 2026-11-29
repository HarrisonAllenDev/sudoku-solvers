// Genetic algorithm Sudoku solver
//
// Build:  g++ -O2 -std=c++17 -o genetic genetic.cpp
// Run:    ./genetic
//
//
// Fitness (lower is better, 0 means solved):
//     duplicates in all rows and columns
//     + GIVEN_CONFLICT_PENALTY for every cell that repeats a given number
//       in its row or column
//


#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;


// Settings


const double CROSSOVER_CHANCE = 0.85;        // chance a child is made by crossover
const double MUTATION_CHANCE = 0.4;          // chance a child is mutated 
const int MAX_SWAPS_PER_MUTATION = 2;        // a mutation does 1 or 2 swaps
const double ELITE_FRACTION = 0.02;          // best 2% survive unchanged
const int GIVEN_CONFLICT_PENALTY = 10;       // extra cost for repeating a given number
const int SURVIVORS_OF_CATACLYSM = 2;        // grids kept when a cataclysm happens
const int FULL_RESTART_EVERY = 4;            // every 4th cataclysm keeps nobody
const double BOXES_TO_RESHUFFLE = 0.4;       // how much survivor copies get scrambled
const int MAX_SECONDS = 600;                 // give up after 10 minutes
const int PRINT_EVERY_GENERATIONS = 500;     // how often to print progress

// Settings that depend on the puzzle size
struct SizeSettings {
    int populationSize;
    int tournamentSize;
    int generationsBeforeCataclysm;   // generations without improvement
};

SizeSettings settingsForSize(int size) {  //larger boards would need a higher population and would likely take more generations to converge.
    if (size == 9)  return {200, 3, 150}; //Thus needing more generations before Cataclysm
    if (size == 16) return {500, 2, 300}; 
    return {800, 2, 400};             // 25x25 // 800, 2, 400
}


typedef vector<vector<int>> Grid;

struct PuzzleChoice {
    int size;
    string difficulty;
    Grid grid;
};

vector<PuzzleChoice> builtInPuzzles() {
    vector<PuzzleChoice> puzzles;

    puzzles.push_back({9, "easy", {
        {0, 0, 5, 0, 4, 7, 0, 0, 1},
        {7, 0, 0, 0, 0, 0, 0, 5, 6},
        {3, 4, 1, 0, 6, 0, 9, 0, 2},
        {5, 0, 3, 0, 2, 4, 0, 0, 0},
        {0, 1, 9, 6, 3, 0, 7, 2, 8},
        {0, 0, 8, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 8, 2, 5, 0, 0},
        {1, 2, 7, 4, 0, 9, 0, 0, 3},
        {0, 5, 0, 0, 1, 0, 0, 0, 0},
    }});

    puzzles.push_back({9, "medium", {
        {0, 0, 6, 0, 2, 0, 9, 0, 0},
        {7, 1, 0, 0, 0, 3, 0, 2, 0},
        {4, 0, 0, 9, 1, 0, 6, 0, 7},
        {0, 9, 0, 0, 0, 0, 5, 0, 0},
        {0, 2, 0, 1, 0, 0, 8, 4, 0},
        {0, 0, 4, 5, 0, 8, 0, 0, 0},
        {0, 0, 8, 6, 0, 0, 0, 0, 2},
        {0, 4, 5, 3, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 8, 0, 1, 0, 4},
    }});

    puzzles.push_back({9, "hard", {
        {5, 1, 0, 0, 0, 0, 4, 0, 0},
        {0, 0, 0, 8, 3, 0, 0, 0, 0},
        {4, 6, 0, 2, 0, 0, 0, 7, 0},
        {7, 0, 0, 0, 0, 0, 0, 9, 0},
        {8, 0, 0, 0, 0, 3, 0, 2, 1},
        {0, 0, 0, 0, 0, 6, 0, 0, 0},
        {1, 5, 0, 0, 0, 0, 6, 0, 0},
        {0, 0, 0, 0, 0, 9, 2, 8, 7},
        {9, 0, 0, 0, 0, 0, 0, 0, 0},
    }});

    puzzles.push_back({16, "easy", {
        { 0, 11,  1,  0,  0,  2,  0, 13,  6, 14,  0,  0,  5,  0, 10,  0},
        { 6,  0, 10,  0,  0,  0,  0,  0,  0,  8,  7, 12,  0,  0,  0,  0},
        { 0, 16,  0,  9,  6, 15, 12,  0,  0,  1,  5,  0,  7,  0, 11,  8},
        { 0,  0,  2,  0,  7, 14,  1,  0,  0, 16, 10,  0, 12, 13,  0,  3},
        {15,  5, 16,  0,  8,  0,  0,  0,  3,  9,  2,  0, 11, 10,  0,  4},
        {13,  7,  0,  2, 15,  0,  3,  0,  1, 12, 11, 10, 14,  0,  8,  5},
        { 0,  0,  8,  0,  2, 11,  0,  0,  0,  0,  0, 14,  0,  9,  0,  0},
        { 0, 14,  0, 12,  0, 10,  0,  0,  0, 13,  6,  0,  0,  3,  0,  0},
        { 5,  8,  6,  0,  0, 12,  0,  7,  0,  0, 16,  0,  4,  2,  0,  0},
        { 0, 12,  7,  3, 11,  4,  0,  0,  5,  0, 14,  1,  0, 15, 16, 10},
        { 2,  1,  0,  0,  0,  3,  0,  0,  4,  6,  0, 15,  8,  5,  0, 11},
        { 0,  0,  0,  0, 14,  0,  0,  0,  9,  7,  8, 11,  0,  0,  0,  0},
        { 0, 10,  3, 15,  0,  6, 16, 14,  7, 11,  0,  5,  2,  8,  4,  0},
        { 0,  6,  5,  0,  3,  0,  0, 11,  0, 10,  9,  0,  0, 12,  0, 15},
        {16,  0,  0, 13,  0,  0,  9,  5, 12, 15,  0,  0,  0,  0, 14,  1},
        {14,  0, 12,  8, 13,  0,  0, 15, 16,  4,  0,  0,  3,  0,  0,  6},
    }});

    puzzles.push_back({16, "medium", {
        { 0,  0,  6,  9,  0,  0, 16,  0,  0, 11,  2,  0,  0,  0,  0,  0},
        { 4, 15,  3,  0, 12, 11,  0,  9,  0,  6,  0,  7, 16,  1,  0,  0},
        {11,  0, 12,  0,  0,  8,  0,  0,  9,  0, 15,  3,  0,  4,  6,  0},
        { 0, 14,  5,  0, 13,  2,  3,  6,  8,  0,  0,  0,  9, 11, 15, 12},
        { 7, 13,  0,  0,  0,  3, 15,  5, 11,  0,  8,  0,  0,  0,  2,  4},
        { 0, 12,  9,  0,  1, 14,  4, 10,  0,  0,  7, 16,  0,  0, 13, 11},
        { 3,  0, 10,  5,  0,  0,  0,  0,  4, 14,  0,  0,  8, 16,  0,  1},
        { 0,  0,  4,  0, 16,  7,  0,  8,  0,  0,  0,  9,  3,  0, 10,  0},
        {14,  0,  8, 10,  3,  4,  0,  2, 16,  0,  0,  0,  1,  0,  0,  0},
        { 0,  0,  7, 13,  0,  0,  0,  0, 10,  0, 12,  0,  0,  2,  0,  0},
        { 2,  0, 11,  0, 10,  0,  1,  0,  6,  9, 13,  8,  0, 15,  0, 14},
        { 5,  3, 16,  0,  0,  0,  6,  0,  0,  7,  1,  4, 13,  8,  0,  0},
        {16,  6,  2,  4,  9,  0,  0, 13,  0,  0,  0, 11,  0,  0,  1,  0},
        {12,  0,  1,  3, 15,  0,  0,  0, 14,  0, 10,  0,  0, 13,  0,  0},
        {10,  5,  0,  0,  0,  0,  0,  0,  1, 12,  9,  0,  2,  7,  0,  0},
        { 9,  0,  0, 14,  0,  1,  0,  3,  0,  0, 16,  6,  0, 10, 11,  0},
    }});

    puzzles.push_back({16, "hard", {
        {13,  0,  8,  5,  0,  3, 12, 16,  9,  1,  0,  0,  4,  6,  0,  2},
        {10,  0,  0,  6, 15,  0,  2,  0,  5, 13, 11,  0,  1,  3,  0,  9},
        { 2,  0,  0,  0,  0,  1,  0,  0,  3,  0,  0,  0,  0,  0, 13,  0},
        {15,  0, 11,  0, 13,  0,  0,  9,  0,  0,  0,  6, 16, 10,  7,  0},
        { 0,  0,  2, 11,  8,  0, 10,  0,  0, 12,  0,  0, 13, 16, 14,  0},
        { 7,  6,  3,  0, 12,  2,  1,  0,  0,  0,  4, 14,  0, 15,  0,  0},
        { 0, 10,  0, 14,  0,  0,  0,  0,  8,  0,  0,  0,  0, 12,  0,  0},
        { 0, 13, 15,  0, 14,  0,  0,  0,  0,  0,  0, 11,  0,  0,  0,  0},
        { 0, 12,  0, 15,  0,  6,  0,  0,  0,  4,  3,  9,  0, 11,  0,  0},
        { 0,  3,  0,  0,  0,  0,  5,  0,  0,  0,  6,  0,  0,  0, 15,  0},
        {11,  2,  0,  4,  0,  0,  0, 10,  0,  7,  5, 12,  9,  0,  0, 16},
        { 0,  0,  0,  0,  2,  0,  3, 15,  0,  8, 10, 13, 12,  0,  4,  0},
        { 6,  5,  4,  0,  0, 10,  0,  1,  0,  0, 14,  0,  0,  0,  8,  0},
        { 9,  0, 16,  0,  5,  0, 14,  0,  7,  0,  0, 10,  0, 13,  6,  0},
        {14,  0,  0, 10,  3,  0,  8,  4,  0,  6,  0,  0,  7,  0,  0,  0},
        { 3,  0,  0,  0,  0, 16,  0, 11,  4,  2, 12,  0,  0,  1,  0,  0},
    }});

    puzzles.push_back({25, "", {
        { 0,  0,  0,  0,  3,  0,  0, 19,  0,  0,  0,  0,  0, 13,  0, 24, 20,  2, 22,  0,  0,  0,  8,  6,  0},
        { 0, 15,  0,  0,  0,  5,  4,  0,  0,  8,  0,  6, 19,  0,  0, 23,  9,  0,  0,  0, 24, 14,  0, 25, 17},
        {22,  0,  0, 20,  0,  9,  2, 18, 15,  3,  0, 11, 23,  0, 10, 21,  0,  0, 17, 14,  0, 13,  7,  0,  0},
        { 8,  0,  6,  4,  9,  0,  0,  0, 24,  0,  0,  0,  3, 15,  0,  0,  0, 11, 18, 25, 23,  0, 21, 10,  0},
        {17, 24, 14,  5,  7, 11,  0,  0,  0, 22, 12,  0,  0, 21,  4,  0,  0, 10,  0, 13,  9,  2,  3, 20, 16},
        { 0,  0,  0,  0,  0,  0,  0,  0,  9, 25,  0,  0,  0,  0,  0, 20,  0,  0,  0,  5,  0,  0,  0, 13,  0},
        { 0,  0, 21,  7, 19, 18,  0,  0,  0,  6, 11, 10, 24, 25,  9,  8, 17,  0,  0, 16, 20, 12,  0, 15,  0},
        { 0,  0,  0,  0, 23,  0, 14,  0,  0, 13,  0,  1,  6,  2, 17,  0, 22,  0,  0, 19,  0, 11,  5,  0,  0},
        { 0,  9,  0, 14,  0,  0,  3,  0, 16, 19,  0,  0, 15,  0, 12,  4,  6,  0,  2, 11,  0, 10, 24,  8, 23},
        { 0, 16,  0,  0,  2, 24, 11, 17, 22, 12,  0,  0, 20, 14,  7,  0,  3, 25, 21,  0,  0,  0,  1,  0,  6},
        { 0,  0, 23, 13,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 21,  0, 16,  0,  7, 18,  0,  0,  0,  0,  0},
        { 0,  0,  0,  2,  8,  0, 20,  0, 25,  0,  0, 22, 13,  0, 11,  0,  4,  9,  0, 12, 21,  0,  0,  3, 18},
        { 0,  0, 18,  0, 22,  0, 15,  0, 14, 23,  0, 25, 16,  0,  0,  2,  0,  0, 11,  1,  0,  7,  0, 17,  0},
        {19, 10, 11,  0, 24, 21,  9,  0,  0, 18,  0,  0,  0,  1,  0,  0, 23,  0,  0,  0,  4, 25, 13, 22, 20},
        { 0,  0,  0,  0,  5,  0, 24,  0,  3,  0,  0, 17, 14,  0,  6,  0, 19,  0,  0,  0, 15,  0,  2,  1,  0},
        { 4,  0, 19,  0,  0, 23,  0,  0,  1, 15,  0,  0,  0,  0,  0,  0,  0,  0,  0, 10,  0, 21,  0,  0,  0},
        {21, 17,  0,  0, 18,  2,  0, 14, 12,  0,  6, 24, 10,  4,  1,  0, 11,  0,  0,  7, 13, 15, 20,  0,  0},
        {12, 22,  7, 15,  0,  0,  8,  0, 20, 10,  0, 19, 25,  3,  0,  0,  2, 16, 23, 21,  0, 24,  0,  0,  1},
        {10,  0,  0,  0,  0,  0, 13,  0,  0,  0,  0, 14,  0,  0,  0, 12,  0,  0, 20,  6,  5,  3,  0,  0,  9},
        { 5,  2,  0,  6,  0,  0,  0,  0,  0,  0,  7,  0,  0,  9, 20,  1, 14,  0,  0, 15, 22,  0, 10, 23,  0},
        { 0,  0, 22, 17, 10,  0, 12,  5,  0,  0,  0,  0,  9, 20, 25,  0,  0,  4, 14, 24,  6,  0, 16, 19, 21},
        { 0,  3,  0,  0,  0,  0, 17,  7,  0,  0,  0,  0,  4, 10,  0,  0, 21,  0,  1,  0,  0,  0,  0,  0,  0},
        { 0,  0,  0,  8,  0, 16, 25,  0,  0, 20, 13,  7,  0, 11, 19, 18,  0,  0,  3,  0,  0,  4, 23, 24,  0},
        { 6, 23,  2,  1,  0,  0,  0, 15, 19,  0,  0,  0, 22, 17,  0,  0, 10, 13, 25,  0,  0,  5, 18, 12,  0},
        { 0,  0, 13, 25,  0,  0, 23,  0,  0,  0, 14,  0,  0,  6,  0, 16,  0,  0, 19, 20,  0,  0, 15,  0,  0},
    }});

    return puzzles;
}


// Puzzle information that never changes during a run


struct Cell {
    int row;
    int column;
};

struct Puzzle {
    int size;                                   // 9, 16 or 25
    int boxSize;                                // 3, 4 or 5
    Grid givens;                                // the starting grid
    vector<vector<bool>> rowHasGiven;           // rowHasGiven[row][number]
    vector<vector<bool>> columnHasGiven;        // columnHasGiven[column][number]
    vector<vector<Cell>> emptyCellsInBox;       // the cells we are allowed to change
    vector<vector<int>> missingNumbersInBox;    // the numbers each box still needs
    vector<int> boxOfCell;                      // box number for row * size + column
};

Puzzle setUpPuzzle(const Grid& givens) {
    Puzzle puzzle;
    puzzle.size = givens.size();
    puzzle.boxSize = (int)round(sqrt(puzzle.size));
    puzzle.givens = givens;

    int size = puzzle.size;
    puzzle.rowHasGiven.assign(size, vector<bool>(size + 1, false));
    puzzle.columnHasGiven.assign(size, vector<bool>(size + 1, false));
    for (int row = 0; row < size; row++) {
        for (int column = 0; column < size; column++) {
            int number = givens[row][column];
            if (number != 0) {
                puzzle.rowHasGiven[row][number] = true;
                puzzle.columnHasGiven[column][number] = true;
            }
        }
    }

    puzzle.emptyCellsInBox.assign(size, vector<Cell>());
    puzzle.missingNumbersInBox.assign(size, vector<int>());
    puzzle.boxOfCell.assign(size * size, 0);

    for (int box = 0; box < size; box++) {
        int firstRow = (box / puzzle.boxSize) * puzzle.boxSize;
        int firstColumn = (box % puzzle.boxSize) * puzzle.boxSize;
        vector<bool> numberIsInBox(size + 1, false);

        for (int row = firstRow; row < firstRow + puzzle.boxSize; row++) {
            for (int column = firstColumn; column < firstColumn + puzzle.boxSize; column++) {
                puzzle.boxOfCell[row * size + column] = box;
                if (givens[row][column] == 0) {
                    puzzle.emptyCellsInBox[box].push_back({row, column});
                } else {
                    numberIsInBox[givens[row][column]] = true;
                }
            }
        }
        for (int number = 1; number <= size; number++) {
            if (!numberIsInBox[number]) {
                puzzle.missingNumbersInBox[box].push_back(number);
            }
        }
    }
    return puzzle;
}


// Random numbers


mt19937 randomGenerator(random_device{}());

// Random whole number from low to high (both included)
int randomNumber(int low, int high) {
    uniform_int_distribution<int> distribution(low, high);
    return distribution(randomGenerator);
}

// Returns true with the given probability (0.0 to 1.0)
bool randomChance(double probability) {
    uniform_real_distribution<double> distribution(0.0, 1.0);
    return distribution(randomGenerator) < probability;
}


// Individuals and fitness


struct Individual {
    Grid grid;
    int fitness;
};

// Counts how many times each number appears in each row and column.
// rowCounts[row][number] and columnCounts[column][number]
void countNumbers(const Puzzle& puzzle, const Grid& grid,
                  vector<vector<int>>& rowCounts, vector<vector<int>>& columnCounts) {
    int size = puzzle.size;
    rowCounts.assign(size, vector<int>(size + 1, 0));
    columnCounts.assign(size, vector<int>(size + 1, 0));
    for (int row = 0; row < size; row++) {
        for (int column = 0; column < size; column++) {
            int number = grid[row][column];
            rowCounts[row][number]++;
            columnCounts[column][number]++;
        }
    }
}

int countDuplicates(const Puzzle& puzzle, const Grid& grid) {
    vector<vector<int>> rowCounts, columnCounts;
    countNumbers(puzzle, grid, rowCounts, columnCounts);
    int duplicates = 0;
    for (int line = 0; line < puzzle.size; line++) {
        for (int number = 1; number <= puzzle.size; number++) {
            if (rowCounts[line][number] > 1) duplicates += rowCounts[line][number] - 1;
            if (columnCounts[line][number] > 1) duplicates += columnCounts[line][number] - 1;
        }
    }
    return duplicates;
}

// How many times a changeable cell repeats a given number in its row or column
int countGivenConflicts(const Puzzle& puzzle, const Grid& grid) {
    int conflicts = 0;
    for (int box = 0; box < puzzle.size; box++) {
        for (const Cell& cell : puzzle.emptyCellsInBox[box]) {
            int number = grid[cell.row][cell.column];
            if (puzzle.rowHasGiven[cell.row][number]) conflicts++;
            if (puzzle.columnHasGiven[cell.column][number]) conflicts++;
        }
    }
    return conflicts;
}

int calculateFitness(const Puzzle& puzzle, const Grid& grid) {
    return countDuplicates(puzzle, grid)
         + GIVEN_CONFLICT_PENALTY * countGivenConflicts(puzzle, grid);
}

// Fills one box's empty cells with its missing numbers in random order
void shuffleBox(const Puzzle& puzzle, Grid& grid, int box) {
    vector<int> numbers = puzzle.missingNumbersInBox[box];
    shuffle(numbers.begin(), numbers.end(), randomGenerator);
    for (size_t index = 0; index < numbers.size(); index++) {
        Cell cell = puzzle.emptyCellsInBox[box][index];
        grid[cell.row][cell.column] = numbers[index];
    }
}

Individual createRandomIndividual(const Puzzle& puzzle) {
    Individual individual;
    individual.grid = puzzle.givens;
    for (int box = 0; box < puzzle.size; box++) {
        shuffleBox(puzzle, individual.grid, box);
    }
    individual.fitness = calculateFitness(puzzle, individual.grid);
    return individual;
}


// Step 1: Tournament selection
// Pick a few random individuals and return the best of them.
// ============================================================================

const Individual& tournamentSelect(const vector<Individual>& population, int tournamentSize) {
    int bestIndex = randomNumber(0, population.size() - 1);
    for (int round = 1; round < tournamentSize; round++) {
        int challengerIndex = randomNumber(0, population.size() - 1);
        if (population[challengerIndex].fitness < population[bestIndex].fitness) {
            bestIndex = challengerIndex;
        }
    }
    return population[bestIndex];
}


// Step 2: Crossover
// For each box, the child takes that box from parent A or parent B (50/50).
// Boxes stay correct because every box is copied whole.
// ============================================================================

Grid crossover(const Puzzle& puzzle, const Grid& parentA, const Grid& parentB) {
    Grid child = parentA;
    for (int box = 0; box < puzzle.size; box++) {
        if (randomChance(0.5)) {
            for (const Cell& cell : puzzle.emptyCellsInBox[box]) {
                child[cell.row][cell.column] = parentB[cell.row][cell.column];
            }
        }
    }
    return child;
}


// Step 3: Conflict based swap mutation
// Pick a cell that is part of a duplicate and swap it with another
// changeable cell in the same box. The box stays correct.
// ============================================================================

void mutate(const Puzzle& puzzle, Grid& grid) {
    int numberOfSwaps = randomNumber(1, MAX_SWAPS_PER_MUTATION);

    for (int swapNumber = 0; swapNumber < numberOfSwaps; swapNumber++) {
        vector<vector<int>> rowCounts, columnCounts;
        countNumbers(puzzle, grid, rowCounts, columnCounts);

        // Find every changeable cell whose number is repeated in its row or column
        vector<Cell> cellsWithDuplicates;
        for (int box = 0; box < puzzle.size; box++) {
            if (puzzle.emptyCellsInBox[box].size() < 2) continue;   // nothing to swap with
            for (const Cell& cell : puzzle.emptyCellsInBox[box]) {
                int number = grid[cell.row][cell.column];
                if (rowCounts[cell.row][number] > 1 || columnCounts[cell.column][number] > 1) {
                    cellsWithDuplicates.push_back(cell);
                }
            }
        }
        if (cellsWithDuplicates.empty()) return;

        Cell first = cellsWithDuplicates[randomNumber(0, cellsWithDuplicates.size() - 1)];
        const vector<Cell>& cellsInSameBox =
            puzzle.emptyCellsInBox[puzzle.boxOfCell[first.row * puzzle.size + first.column]];

        Cell second = first;
        while (second.row == first.row && second.column == first.column) {
            second = cellsInSameBox[randomNumber(0, cellsInSameBox.size() - 1)];
        }
        swap(grid[first.row][first.column], grid[second.row][second.column]);
    }
}


// Step 4: Generational replacement with elitism
// ============================================================================

bool sortByFitness(const Individual& first, const Individual& second) {
    return first.fitness < second.fitness;
}

// The best `count` individuals, skipping exact copies of each other
vector<Individual> bestDifferentIndividuals(vector<Individual> population, int count) {
    sort(population.begin(), population.end(), sortByFitness);
    vector<Individual> chosen;
    for (const Individual& candidate : population) {
        bool alreadyChosen = false;
        for (const Individual& other : chosen) {
            if (other.grid == candidate.grid) {
                alreadyChosen = true;
                break;
            }
        }
        if (!alreadyChosen) chosen.push_back(candidate);
        if ((int)chosen.size() == count) break;
    }
    return chosen;
}

vector<Individual> makeNextGeneration(const Puzzle& puzzle, const vector<Individual>& population,
                                      const SizeSettings& settings) {
    int eliteCount = max(1, (int)round(ELITE_FRACTION * population.size()));
    vector<Individual> nextGeneration = bestDifferentIndividuals(population, eliteCount);

    while (nextGeneration.size() < population.size()) {
        const Individual& parentA = tournamentSelect(population, settings.tournamentSize);
        const Individual& parentB = tournamentSelect(population, settings.tournamentSize);

        Individual child;
        if (randomChance(CROSSOVER_CHANCE)) {
            child.grid = crossover(puzzle, parentA.grid, parentB.grid);
        } else {
            child.grid = parentA.grid;
        }
        if (randomChance(MUTATION_CHANCE)) {
            mutate(puzzle, child.grid);
        }
        child.fitness = calculateFitness(puzzle, child.grid);
        nextGeneration.push_back(child);
    }
    return nextGeneration;
}


// Step 5: Cataclysm
// Keep the best few grids. Half of the rest are scrambled copies of them,
// the other half are brand new random grids.
// A full restart keeps nobody and makes every grid brand new.
// ============================================================================

vector<Individual> cataclysm(const Puzzle& puzzle, const vector<Individual>& population,
                             bool fullRestart) {
    vector<Individual> newPopulation;
    if (fullRestart) {
        while (newPopulation.size() < population.size()) {
            newPopulation.push_back(createRandomIndividual(puzzle));
        }
        return newPopulation;
    }

    vector<Individual> survivors = bestDifferentIndividuals(population, SURVIVORS_OF_CATACLYSM);
    newPopulation = survivors;

    int scrambledCopies = (population.size() - survivors.size()) / 2;
    int boxesToShuffle = max(1, (int)round(BOXES_TO_RESHUFFLE * puzzle.size));

    for (int copyNumber = 0; copyNumber < scrambledCopies; copyNumber++) {
        Individual copy = survivors[copyNumber % survivors.size()];
        for (int count = 0; count < boxesToShuffle; count++) {
            shuffleBox(puzzle, copy.grid, randomNumber(0, puzzle.size - 1));
        }
        copy.fitness = calculateFitness(puzzle, copy.grid);
        newPopulation.push_back(copy);
    }
    while (newPopulation.size() < population.size()) {
        newPopulation.push_back(createRandomIndividual(puzzle));
    }
    return newPopulation;
}


// Printing and checking
// ============================================================================

void printGrid(const Puzzle& puzzle, const Grid& grid) {
    int width = (puzzle.size >= 10) ? 2 : 1;
    for (int row = 0; row < puzzle.size; row++) {
        if (row > 0 && row % puzzle.boxSize == 0) {
            cout << string((width + 1) * puzzle.size + 2 * (puzzle.boxSize - 1), '-') << "\n";
        }
        for (int column = 0; column < puzzle.size; column++) {
            if (column > 0 && column % puzzle.boxSize == 0) cout << "| ";
            string number = to_string(grid[row][column]);
            cout << string(width - number.size(), ' ') << number << " ";
        }
        cout << "\n";
    }
}

// Full check: givens unchanged and every row, column and box has 1..size once
bool isCorrectSolution(const Puzzle& puzzle, const Grid& grid) {
    int size = puzzle.size;
    for (int row = 0; row < size; row++) {
        for (int column = 0; column < size; column++) {
            if (puzzle.givens[row][column] != 0 && grid[row][column] != puzzle.givens[row][column]) {
                return false;
            }
        }
    }
    for (int box = 0; box < size; box++) {
        int firstRow = (box / puzzle.boxSize) * puzzle.boxSize;
        int firstColumn = (box % puzzle.boxSize) * puzzle.boxSize;
        vector<bool> seen(size + 1, false);
        for (int row = firstRow; row < firstRow + puzzle.boxSize; row++) {
            for (int column = firstColumn; column < firstColumn + puzzle.boxSize; column++) {
                if (seen[grid[row][column]]) return false;
                seen[grid[row][column]] = true;
            }
        }
    }
    return countDuplicates(puzzle, grid) == 0;
}


// Menu
// ============================================================================

int askForChoice(const string& question, const vector<string>& options) {
    while (true) {
        cout << question << "\n";
        for (size_t index = 0; index < options.size(); index++) {
            cout << "  " << index + 1 << ") " << options[index] << "\n";
        }
        cout << "> ";
        string answer;
        if (!getline(cin, answer)) exit(0);
        try {
            int choice = stoi(answer);
            if (choice >= 1 && choice <= (int)options.size()) return choice - 1;
        } catch (...) {
        }
        cout << "Please type a number from 1 to " << options.size() << ".\n\n";
    }
}

PuzzleChoice choosePuzzle() {
    vector<PuzzleChoice> puzzles = builtInPuzzles();

    vector<int> sizes = {9, 16, 25};
    int sizeChoice = askForChoice("Which puzzle size?", {"9x9", "16x16", "25x25"});
    int size = sizes[sizeChoice];

    vector<PuzzleChoice> puzzlesOfThisSize;
    for (const PuzzleChoice& puzzle : puzzles) {
        if (puzzle.size == size) puzzlesOfThisSize.push_back(puzzle);
    }
    if (puzzlesOfThisSize.size() == 1) return puzzlesOfThisSize[0];

    vector<string> difficulties;
    for (const PuzzleChoice& puzzle : puzzlesOfThisSize) difficulties.push_back(puzzle.difficulty);
    cout << "\n";
    int difficultyChoice = askForChoice("Which difficulty?", difficulties);
    return puzzlesOfThisSize[difficultyChoice];
}


// Main


int main() {
    PuzzleChoice choice = choosePuzzle();
    Puzzle puzzle = setUpPuzzle(choice.grid);
    SizeSettings settings = settingsForSize(puzzle.size);

    cout << "\nSolving the " << puzzle.size << "x" << puzzle.size << " "
         << choice.difficulty << (choice.difficulty.empty() ? "" : " ") << "puzzle "
         << "(population " << settings.populationSize << ")...\n\n";

    auto startTime = chrono::steady_clock::now();

    vector<Individual> population;
    for (int count = 0; count < settings.populationSize; count++) {
        population.push_back(createRandomIndividual(puzzle));
    }

    Individual bestEver = bestDifferentIndividuals(population, 1)[0];

    // Cataclysms are triggered by the population's own progress since the last
    // cataclysm, so each new population gets a fair chance to improve.
    int bestSinceLastCataclysm = bestEver.fitness;
    int generationsWithoutImprovement = 0;
    int generation = 0;
    int cataclysmCount = 0;
    double secondsElapsed = 0;

    while (bestEver.fitness > 0 && secondsElapsed < MAX_SECONDS) {
        generation++;
        population = makeNextGeneration(puzzle, population, settings);

        Individual bestThisGeneration = bestDifferentIndividuals(population, 1)[0];
        if (bestThisGeneration.fitness < bestEver.fitness) {
            bestEver = bestThisGeneration;
        }

        if (bestThisGeneration.fitness < bestSinceLastCataclysm) {
            bestSinceLastCataclysm = bestThisGeneration.fitness;
            generationsWithoutImprovement = 0;
        } else {
            generationsWithoutImprovement++;
        }

        if (generationsWithoutImprovement >= settings.generationsBeforeCataclysm) {
            cataclysmCount++;
            bool fullRestart = (cataclysmCount % FULL_RESTART_EVERY == 0);
            population = cataclysm(puzzle, population, fullRestart);
            bestSinceLastCataclysm = bestDifferentIndividuals(population, 1)[0].fitness;
            generationsWithoutImprovement = 0;
        }

        secondsElapsed = chrono::duration<double>(chrono::steady_clock::now() - startTime).count();

        if (generation % PRINT_EVERY_GENERATIONS == 0) {
            cout << "Generation " << generation
                 << "   best fitness " << bestEver.fitness
                 << "   cataclysms " << cataclysmCount
                 << "   " << (int)secondsElapsed << "s\n";
        }
    }

    cout << "\n";
    if (bestEver.fitness == 0) {
        cout << "Solved in " << generation << " generations ("
             << secondsElapsed << " seconds, " << cataclysmCount << " cataclysms)\n\n";
    } else {
        cout << "Not solved after " << MAX_SECONDS << " seconds. Best fitness: "
             << bestEver.fitness << "\n\n";
    }
    printGrid(puzzle, bestEver.grid);
    cout << "\nCorrect solution: " << (isCorrectSolution(puzzle, bestEver.grid) ? "yes" : "no") << "\n";
    return 0;
}