# Original code taken from https://github.com/aurbano/sudoku_py
# Code modified by Jonathan Helms and Harrison Allen to fit CSC 2400 project requrirements

import numpy as np
from math import sqrt
import time


class SudokuSolver:
    def __init__(self, sudoku, size):
        # Initialise the related cells cache
        self.related_cells = dict()
        self.size = size
        self.sqrt_size = int(sqrt(size))
        self.calculate_relations()

        self.analyser = SudokuAnalyser(sudoku, self.related_cells, size)

    def solve(self):
        if not self.analyser.sudoku.is_valid():
            return False

        return self.analyser.solve()

    def get_solution(self):
        return self.analyser.get_solution()

    def calculate_relations(self):
        for r in range(0, self.size):
            for c in range(0, self.size):
                coords = (c, r)
                self.related_cells[coords] = self.get_related_cells(coords)

    def get_related_cells(self, coords):
        # return a list of all cells that are constrained by this one
        # same row, col and square

        related = list()

        for i in range(0, self.size):
            related.append((i, coords[1]))
            related.append((coords[0], i))

        square_x = int((coords[0]) / self.sqrt_size) * self.sqrt_size
        square_y = int((coords[1]) / self.sqrt_size) * self.sqrt_size

        for x in range(0, self.sqrt_size):
            for y in range(0, self.sqrt_size):
                related.append((square_x + x, square_y + y))

        related_set = set(related)
        related_set.remove(coords)

        return related_set


class SudokuAnalyser:
    def __init__(self, sudoku, related_cells, size, possible_values=None):
        self.related_cells = related_cells
        self.size = size
        self.sqrt_size = int(sqrt(size))

        self.sudoku = Sudoku(sudoku, related_cells, size, possible_values)
        self.is_valid = True

        if possible_values == None:
            self.ac3_all()
            self.is_valid = self.sudoku.is_valid()

    def ac3_all(self):
        sudoku = self.sudoku
        queue = self.sudoku.get_unfinished_possible_values()

        while len(queue) > 0:
            element = queue.pop()
            element_values = self.sudoku.possible_values[element]

            # get all related cells that have definitive values set
            r_all = sudoku.related_cells[element]

            changed = False

            for related in r_all:
                if element not in sudoku.possible_values:
                    continue

                value = sudoku.grid[related[1]][related[0]]

                if value in element_values:
                    sudoku.possible_values[element].remove(value)

                    if len(sudoku.possible_values[element]) == 1:
                        (last_val,) = sudoku.possible_values[element]
                        # last element
                        self.sudoku.grid[element[1]][element[0]] = last_val
                        del self.sudoku.possible_values[element]
                        changed = True

            if changed:
                # The element changed
                related_unfinished = sudoku.get_unfinished_cells(
                    r_all
                )
                for item in related_unfinished:
                    queue.add(item)

    def apply_value(self, coord, value):
        new_possible_values = dict()
        for k, v in self.sudoku.possible_values.items():
            new_possible_values[k] = v.copy()

        new_solver = SudokuAnalyser(
            self.sudoku.grid,
            self.related_cells,
            self.size,
            new_possible_values
        )

        new_solver.is_valid = new_solver.sudoku.set_value(coord, value)

        return new_solver

    def search(self):
        queue = [(k, v) for k, v in self.sudoku.possible_values.items()]
        queue.sort(key=lambda item: len(item[1]))

        while len(queue) > 0:
            coords, poss = queue.pop(0)

            for value in poss:
                # Apply this value and analyse down this branch
                new_solver = self.apply_value(coords, value)

                if new_solver.solve():
                    self.sudoku = new_solver.sudoku
                    return True

            # Completed this branch - no valid values found
            break

        # No valid values at this depth, backtrack out
        return False

    def solve(self):
        if not self.is_valid:
            return False

        if self.sudoku.is_finished() and self.is_valid:
            # Solved!
            return True

        if not self.is_valid:
            return False

        solved = self.search()

        return solved and self.sudoku.is_finished() and self.is_valid

    def get_solution(self):
        if not self.sudoku.is_finished() or not self.is_valid:
            return np.full((self.size, self.size), -1)

        return self.sudoku.grid


class Sudoku:
    def __init__(self, grid, related_cells, size, possible_values=None):
        self.grid = np.copy(grid)
        self.related_cells = related_cells
        self.size = size
        self.sqrt_size = int(sqrt(size))

        if possible_values is None:
            self.possible_values = self.initial_possible_values()
        else:
            self.possible_values = possible_values

    # initial possible values without any pruning
    def initial_possible_values(self):
        possibilities = dict()

        for r in range(0, self.size):
            for c in range(0, self.size):
                coords = (c, r)
                cell = self.grid[coords[1]][coords[0]]

                if cell == 0:
                    possibilities[coords] = set(range(1, (self.size + 1)))

        return possibilities

    def is_finished(self):
        return len(self.possible_values) < 1

    def is_valid(self):
        # possible values must be at least one
        for _, values in self.possible_values.items():
            if len(values) == 0:
                return False

        # validate rows/cols
        for i in range(0, self.size):
            row = self.grid[i, :]
            column = self.grid[:, i]

            if (not self.valid_line(row) or not self.valid_line(column)):
                return False

        # validate squares
        for r in range(0, self.size, self.sqrt_size):
            for c in range(0, self.size, self.sqrt_size):
                square = self.grid[0+r:self.sqrt_size+r, 0+c:self.sqrt_size+c]
                if not self.valid_line(square.flatten()):
                    return False

        return True

    # set a value in a coordinate, cascading all updates for forward checking
    def set_value(self, coords, value):
        if coords not in self.possible_values or value not in self.possible_values[coords]:
            return False

        self.grid[coords[1]][coords[0]] = value
        del self.possible_values[coords]

        # update all related cells
        for related in self.related_cells[coords]:
            if related not in self.possible_values:
                if self.grid[related[1]][related[0]] == value:
                    return False

                continue

            related_values = self.possible_values[related]

            related_values.discard(value)

            if len(related_values) == 0:
                return False

            if len(related_values) == 1:
                (last_value,) = related_values
                if not self.set_value(related, last_value):
                    return False

        return True

    def get_unfinished_possible_values(self):
        return set(k for k, v in self.possible_values.items())

    def get_unfinished_cells(self, coord_set):
        return [coord for coord in coord_set if coord in self.possible_values]

    def valid_line(self, line):
        return len(line) == self.size and sum(line) == sum(set(line))


def sudoku_solver():
    """
    Solves a Sudoku puzzle and returns its unique solution.

    Input
        sudoku : 9x9 numpy array
            Empty cells are designated by 0.

    Output
        9x9 numpy array of integers
            It contains the solution, if there is one. If there is no solution, all array entries should be -1.
    """


    sudoku = []

    print("Which grid do you wish to test?")
    print("\n1. 9x9 Easy\n2. 9x9 Medium\n3. 9x9 Hard\n4. 16x16 Easy\n5. 16x16 Medium\n6. 16x16 Hard\n7. 25x25\n8. Quit")
    choice = input("Choice: ")

    while choice not in list(["1", "2", "3", "4", "5", "6", "7", "8"]):
        print("Invalid choice. Please enter a choice 1-8")
        choice = input("Choice: ")

    choice = int(choice)

    while choice != 8:
        if choice == 1:
            sudoku = [
                [0, 0, 5, 0, 4, 7, 0, 0, 1],
                [7, 0, 0, 0, 0, 0, 0, 5, 6],
                [3, 4, 1, 0, 6, 0, 9, 0, 2],
                [5, 0, 3, 0, 2, 4, 0, 0, 0],
                [0, 1, 9, 6, 3, 0, 7, 2, 8],
                [0, 0, 8, 0, 0, 0, 0, 0, 0],
                [0, 0, 0, 0, 8, 2, 5, 0, 0],
                [1, 2, 7, 4, 0, 9, 0, 0, 3],
                [0, 5, 0, 0, 1, 0, 0, 0, 0]
            ]
        elif choice == 2:
            sudoku = [
                [0, 0, 6, 0, 2, 0, 9, 0, 0],
                [7, 1, 0, 0, 0, 3, 0, 2, 0],
                [4, 0, 0, 9, 1, 0, 6, 0, 7],
                [0, 9, 0, 0, 0, 0, 5, 0, 0],
                [0, 2, 0, 1, 0, 0, 8, 4, 0],
                [0, 0, 4, 5, 0, 8, 0, 0, 0],
                [0, 0, 8, 6, 0, 0, 0, 0, 2],
                [0, 4, 5, 3, 0, 0, 0, 0, 0],
                [0, 0, 0, 0, 8, 0, 1, 0, 4]
            ]
        elif choice == 3:
            sudoku = [
                [5, 1, 0, 0, 0, 0, 4, 0, 0],
                [0, 0, 0, 8, 3, 0, 0, 0, 0],
                [4, 6, 0, 2, 0, 0, 0, 7, 0],
                [7, 0, 0, 0, 0, 0, 0, 9, 0],
                [8, 0, 0, 0, 0, 3, 0, 2, 1],
                [0, 0, 0, 0, 0, 6, 0, 0, 0],
                [1, 5, 0, 0, 0, 0, 6, 0, 0],
                [0, 0, 0, 0, 0, 9, 2, 8, 7],
                [9, 0, 0, 0, 0, 0, 0, 0, 0]
            ]
        elif choice == 4:
            sudoku = [
                [0, 11, 1, 0, 0, 2, 0, 13, 6, 14, 0, 0, 5, 0, 10, 0],
                [6, 0, 10, 0, 0, 0, 0, 0, 0, 8, 7, 12, 0, 0, 0, 0],
                [0, 16, 0, 9, 6, 15, 12, 0, 0, 1, 5, 0, 7, 0, 11, 8],
                [0, 0, 2, 0, 7, 14, 1, 0, 0, 16, 10, 0, 12, 13, 0, 3],
                [15, 5, 16, 0, 8, 0, 0, 0, 3, 9, 2, 0, 11, 10, 0, 4],
                [13, 7, 0, 2, 15, 0, 3, 0, 1, 12, 11, 10, 14, 0, 8, 5],
                [0, 0, 8, 0, 2, 11, 0, 0, 0, 0, 0, 14, 0, 9, 0, 0],
                [0, 14, 0, 12, 0, 10, 0, 0, 0, 13, 6, 0, 0, 3, 0, 0],
                [5, 8, 6, 0, 0, 12, 0, 7, 0, 0, 16, 0, 4, 2, 0, 0],
                [0, 12, 7, 3, 11, 4, 0, 0, 5, 0, 14, 1, 0, 15, 16, 10],
                [2, 1, 0, 0, 0, 3, 0, 0, 4, 6, 0, 15, 8, 5, 0, 11],
                [0, 0, 0, 0, 14, 0, 0, 0, 9, 7, 8, 11, 0, 0, 0, 0],
                [0, 10, 3, 15, 0, 6, 16, 14, 7, 11, 0, 5, 2, 8, 4, 0],
                [0, 6, 5, 0, 3, 0, 0, 11, 0, 10, 9, 0, 0, 12, 0, 15],
                [16, 0, 0, 13, 0, 0, 9, 5, 12, 15, 0, 0, 0, 0, 14, 1],
                [14, 0, 12, 8, 13, 0, 0, 15, 16, 4, 0, 0, 3, 0, 0, 6]
            ]
        elif choice == 5:
            sudoku = [
                [0, 0, 6, 9, 0, 0, 16, 0, 0, 11, 2, 0, 0, 0, 0, 0],
                [4, 15, 3, 0, 12, 11, 0, 9, 0, 6, 0, 7, 16, 1, 0, 0],
                [11, 0, 12, 0, 0, 8, 0, 0, 9, 0, 15, 3, 0, 4, 6, 0],
                [0, 14, 5, 0, 13, 2, 3, 6, 8, 0, 0, 0, 9, 11, 15, 12],
                [7, 13, 0, 0, 0, 3, 15, 5, 11, 0, 8, 0, 0, 0, 2, 4],
                [0, 12, 9, 0, 1, 14, 4, 10, 0, 0, 7, 16, 0, 0, 13, 11],
                [3, 0, 10, 5, 0, 0, 0, 0, 4, 14, 0, 0, 8, 16, 0, 1],
                [0, 0, 4, 0, 16, 7, 0, 8, 0, 0, 0, 9, 3, 0, 10, 0],
                [14, 0, 8, 10, 3, 4, 0, 2, 16, 0, 0, 0, 1, 0, 0, 0],
                [0, 0, 7, 13, 0, 0, 0, 0, 10, 0, 12, 0, 0, 2, 0, 0],
                [2, 0, 11, 0, 10, 0, 1, 0, 6, 9, 13, 8, 0, 15, 0, 14],
                [5, 3, 16, 0, 0, 0, 6, 0, 0, 7, 1, 4, 13, 8, 0, 0],
                [16, 6, 2, 4, 9, 0, 0, 13, 0, 0, 0, 11, 0, 0, 1, 0],
                [12, 0, 1, 3, 15, 0, 0, 0, 14, 0, 10, 0, 0, 13, 0, 0],
                [10, 5, 0, 0, 0, 0, 0, 0, 1, 12, 9, 0, 2, 7, 0, 0],
                [9, 0, 0, 14, 0, 1, 0, 3, 0, 0, 16, 6, 0, 10, 11, 0]
            ]
        elif choice == 6:
            sudoku = [
                [13, 0, 8, 5, 0, 3, 12, 16, 9, 1, 0, 0, 4, 6, 0, 2],
                [10, 0, 0, 6, 15, 0, 2, 0, 5, 13, 11, 0, 1, 3, 0, 9],
                [2, 0, 0, 0, 0, 1, 0, 0, 3, 0, 0, 0, 0, 0, 13, 0],
                [15, 0, 11, 0, 13, 0, 0, 9, 0, 0, 0, 6, 16, 10, 7, 0],
                [0, 0, 2, 11, 8, 0, 10, 0, 0, 12, 0, 0, 13, 16, 14, 0],
                [7, 6, 3, 0, 12, 2, 1, 0, 0, 0, 4, 14, 0, 15, 0, 0],
                [0, 10, 0, 14, 0, 0, 0, 0, 8, 0, 0, 0, 0, 12, 0, 0],
                [0, 13, 15, 0, 14, 0, 0, 0, 0, 0, 0, 11, 0, 0, 0, 0],
                [0, 12, 0, 15, 0, 6, 0, 0, 0, 4, 3, 9, 0, 11, 0, 0],
                [0, 3, 0, 0, 0, 0, 5, 0, 0, 0, 6, 0, 0, 0, 15, 0],
                [11, 2, 0, 4, 0, 0, 0, 10, 0, 7, 5, 12, 9, 0, 0, 16],
                [0, 0, 0, 0, 2, 0, 3, 15, 0, 8, 10, 13, 12, 0, 4, 0],
                [6, 5, 4, 0, 0, 10, 0, 1, 0, 0, 14, 0, 0, 0, 8, 0],
                [9, 0, 16, 0, 5, 0, 14, 0, 7, 0, 0, 10, 0, 13, 6, 0],
                [14, 0, 0, 10, 3, 0, 8, 4, 0, 6, 0, 0, 7, 0, 0, 0],
                [3, 0, 0, 0, 0, 16, 0, 11, 4, 2, 12, 0, 0, 1, 0, 0]
            ]
        elif choice == 7:
            sudoku = [
                [0, 0, 0, 0, 3, 0, 0, 19, 0, 0, 0, 0, 0, 13, 0, 24, 20, 2, 22, 0, 0, 0, 8, 6, 0],
                [0, 15, 0, 0, 0, 5, 4, 0, 0, 8, 0, 6, 19, 0, 0, 23, 9, 0, 0, 0, 24, 14, 0, 25, 17],
                [22, 0, 0, 20, 0, 9, 2, 18, 15, 3, 0, 11, 23, 0, 10, 21, 0, 0, 17, 14, 0, 13, 7, 0, 0],
                [8, 0, 6, 4, 9, 0, 0, 0, 24, 0, 0, 0, 3, 15, 0, 0, 0, 11, 18, 25, 23, 0, 21, 10, 0],
                [17, 24, 14, 5, 7, 11, 0, 0, 0, 22, 12, 0, 0, 21, 4, 0, 0, 10, 0, 13, 9, 2, 3, 20, 16],
                [0, 0, 0, 0, 0, 0, 0, 0, 9, 25, 0, 0, 0, 0, 0, 20, 0, 0, 0, 5, 0, 0, 0, 13, 0],
                [0, 0, 21, 7, 19, 18, 0, 0, 0, 6, 11, 10, 24, 25, 9, 8, 17, 0, 0, 16, 20, 12, 0, 15, 0],
                [0, 0, 0, 0, 23, 0, 14, 0, 0, 13, 0, 1, 6, 2, 17, 0, 22, 0, 0, 19, 0, 11, 5, 0, 0],
                [0, 9, 0, 14, 0, 0, 3, 0, 16, 19, 0, 0, 15, 0, 12, 4, 6, 0, 2, 11, 0, 10, 24, 8, 23],
                [0, 16, 0, 0, 2, 24, 11, 17, 22, 12, 0, 0, 20, 14, 7, 0, 3, 25, 21, 0, 0, 0, 1, 0, 6],
                [0, 0, 23, 13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 21, 0, 16, 0, 7, 18, 0, 0, 0, 0, 0],
                [0, 0, 0, 2, 8, 0, 20, 0, 25, 0, 0, 22, 13, 0, 11, 0, 4, 9, 0, 12, 21, 0, 0, 3, 18],
                [0, 0, 18, 0, 22, 0, 15, 0, 14, 23, 0, 25, 16, 0, 0, 2, 0, 0, 11, 1, 0, 7, 0, 17, 0],
                [19, 10, 11, 0, 24, 21, 9, 0, 0, 18, 0, 0, 0, 1, 0, 0, 23, 0, 0, 0, 4, 25, 13, 22, 20],
                [0, 0, 0, 0, 5, 0, 24, 0, 3, 0, 0, 17, 14, 0, 6, 0, 19, 0, 0, 0, 15, 0, 2, 1, 0],
                [4, 0, 19, 0, 0, 23, 0, 0, 1, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 21, 0, 0, 0],
                [21, 17, 0, 0, 18, 2, 0, 14, 12, 0, 6, 24, 10, 4, 1, 0, 11, 0, 0, 7, 13, 15, 20, 0, 0],
                [12, 22, 7, 15, 0, 0, 8, 0, 20, 10, 0, 19, 25, 3, 0, 0, 2, 16, 23, 21, 0, 24, 0, 0, 1],
                [10, 0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 14, 0, 0, 0, 12, 0, 0, 20, 6, 5, 3, 0, 0, 9],
                [5, 2, 0, 6, 0, 0, 0, 0, 0, 0, 7, 0, 0, 9, 20, 1, 14, 0, 0, 15, 22, 0, 10, 23, 0],
                [0, 0, 22, 17, 10, 0, 12, 5, 0, 0, 0, 0, 9, 20, 25, 0, 0, 4, 14, 24, 6, 0, 16, 19, 21],
                [0, 3, 0, 0, 0, 0, 17, 7, 0, 0, 0, 0, 4, 10, 0, 0, 21, 0, 1, 0, 0, 0, 0, 0, 0],
                [0, 0, 0, 8, 0, 16, 25, 0, 0, 20, 13, 7, 0, 11, 19, 18, 0, 0, 3, 0, 0, 4, 23, 24, 0],
                [6, 23, 2, 1, 0, 0, 0, 15, 19, 0, 0, 0, 22, 17, 0, 0, 10, 13, 25, 0, 0, 5, 18, 12, 0],
                [0, 0, 13, 25, 0, 0, 23, 0, 0, 0, 14, 0, 0, 6, 0, 16, 0, 0, 19, 20, 0, 0, 15, 0, 0]
            ]
    
        size = len(sudoku)

        start = time.time()
        sudoku_solver = SudokuSolver(sudoku, size)
        sudoku_solver.solve()
        print(sudoku_solver.get_solution())
        end = time.time()

        print(f"\nSolve Time: {end - start} seconds.")
        enter = input("Press enter to continue...")
        print("Which grid do you wish to test?")
        print("\n1. 9x9 Easy\n2. 9x9 Medium\n3. 9x9 Hard\n4. 16x16 Easy\n5. 16x16 Medium\n6. 16x16 Hard\n7. 25x25\n8. Quit")
        choice = input("Choice: ")
    
        while choice not in list(["1", "2", "3", "4", "5", "6", "7", "8"]):
            print("Invalid choice. Please enter a choice 1-8")
            choice = input("Choice: ")
    
        choice = int(choice)

    print("\nGoodbye!")

if __name__ == "__main__":
    sudoku_solver()