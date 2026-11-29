# Sudoku Solvers

Design of Algorithms Final Project - Completed by Harrison Allen, Hunter Rutkowski, and Jonathan Helms.\
A Comprehensive Comparison of Brute Force, Genetic, and Constraint Propagation Algorithms Across Sudoku Grids.

## Initial Requirements
- Ensure that Python is installed and updated to at least version **3.14.7**
  - This can be checked using ```python --version``` or ```py --version``` in the CLI
- Ensure that the Python numpy library is installed using ```pip install numpy``` or ```pip3 install numpy```

## Running Instructions
To run/test each algorithm, enter the following commands in the Command Line Interface (CLI):
- Brute Force: ```run_brute_force```
- Genetic: ```genetic```
- Constraint Propagation: ```py constraint_propagation.py```

## Test Cases
Each of our test cases were obtained from **_escape-sudoku.com_** using their free 9x9, 16x16, and 25x25 grid generators.\
These grids were then manually converted into C++ 2D Vectors and Python 2D Arrays.\
Each test case is stored in the ```grids``` folder within the repository, as ```.txt``` files. They are also located within each of the programs themselves.

## Results
Results are stored within the ```results``` folder within the repository, which is organized into each of the 3 algorithms.\
These results are stored as screenshots of each of the outputs from running each grid 3 (or in the case of Genetic, 20) times. These were then used to make our final analysis.
