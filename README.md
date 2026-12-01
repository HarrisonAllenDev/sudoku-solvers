# Sudoku Solvers

Design of Algorithms Final Project - Completed by Harrison Allen, Hunter Rutkowski, and Jonathan Helms.\
A Comprehensive Comparison of Brute Force, Genetic, and Constraint Propagation Algorithms Across Sudoku Grids.

## Initial Requirements
- Ensure that Python is installed and updated to at least version **3.14.7**
  - This can be checked using ```python --version``` or ```py --version``` in the CLI
- Ensure that the Python numpy library is installed using ```pip install numpy``` or ```pip3 install numpy```

## Running Instructions
To run/test each algorithm, enter the following commands in the Command Line Interface (CLI):
- **Brute Force:** ```g++ -w src/brute_force.cpp -o brute_force``` to compile the code
  - Enter ```brute_force``` to run the code
- **Genetic:** ```g++ -O2 -std=c++17 -o genetic src/genetic.cpp``` to compile the code
  - Enter ```./genetic``` to run the code
- **Constraint Propagation:** ```py src/constraint_propagation.py``` to compile and run the code

## Test Cases
Each of our test cases were obtained from **_escape-sudoku.com_** using their free 9x9, 16x16, and 25x25 grid generators.\
These grids were then manually converted into C++ 2D Vectors and Python 2D Arrays.\
Each test case is stored in the ```grids``` folder within the repository, as ```.txt``` files. They are also located within each of the programs themselves.

## Algorithms
**Brute Force:**
- Fills empty cells in order, trying 1, 2, … N​
- A value that breaks a row, column or sub-grid rule → backtrack and try the next value​
- Accepts only grids that follow every rule, so with enough time it always finds the solution​
- Stop limit: 2 minutes per run

**Genetic​:**
- One individual = one complete grid​
  - Givens never move​
  - Each sub-grid gets its missing numbers in random order, so sub-grids are always valid​
  - Only rows and columns can contain errors​
- Fitness (lower is better, 0 = solved)​
  - Duplicates in rows and columns + 10 × given conflicts​
  - A clash with a given is certainly wrong, so it costs 10×​
- Population: 200 / 500 / 800 for 9×9 / 16×16 / 25×25​
- Stops at fitness 0 or the time limit​ (same as brute force)

**Constraint Propagation:**
- Each empty cell’s domain starts at 1–N, minus every value already in its row, column and sub-grid​
- Forward checking: when a cell only has 1 possible solution, automatically place that value, and update all other cells in the same row, column, and sub-grid​
- When nothing more can be deduced, backtrack on the remaining cells​
- Always finds the solution: it only removes values that can never be correct​

## Results
Results are stored within the ```results``` folder within the repository, which is organized into each of the 3 algorithms.\
These results are stored as screenshots of each of the outputs from running each grid 3 (or in the case of Genetic, 20) times. These were then used to make our final analysis.

## Example Input/Output
**9x9 Easy Input (C++ and Python):**\
![9x9 easy example input](assets/example.png)\
*This example can also be found in ```grids/9x9/9x9%20-%20easy.txt```*

**9x9 Easy Output (Brute Force):**\
![9x9 easy example output](results/brute-force/9x9%20Easy/9x9%20easy%201.png)\
*This example can also be found in ```results/brute-force/9x9%20Easy/9x9%20easy%201.png```*

## Experimental Results
Results are measured by 3 main factors:
  1. Runtime
  2. Iteration count
  3. Success rate

More details on the specific results can be found in both the ```results``` folder (for specific results) and the ```docs``` folder (for our presentation detailing further information).
