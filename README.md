# PHM311s Discrete Mathematics - Milestone 2 - Group 12

## Project Description
C++17 project covering propositional logic, digital logic circuit simplification, affine cipher, and GCD, with one advanced feature per task, an integrated menu application, and automated tests. No built-in functions are used for the required logic, cipher inverse, or GCD work.

## Students and Responsibilities
| Student | ID | GitHub | Responsibility |
|---|---|---|---|
| Yousef Mohamed Bayomi | 2401322 | YousefMohamed117 | Task 2 - Digital Logic Circuit Simplification (src/Task2_12.cpp) |
| Omar Mohamed Mohey Eldin Abdelrahman | 2200093 | OmarMohey0 | Feature 3 - Brute-force Affine Cipher Breaker |
| Youssef Ehab Said | 2300650 | youehab25-cmd | Task 4 - GCD |
| To be filled |  |  | Task 1 - Valid and Invalid Argument |
| To be filled |  |  | Feature 1 - Counterexample Generator |
| To be filled |  |  | Feature 2 - Karnaugh Map Solver |
| To be filled |  |  | Task 3 - Affine Cipher |
| To be filled |  |  | Feature 4 - Extended Euclidean Algorithm |
| To be filled |  |  | App - Integrated Menu |
| To be filled |  |  | Testing and Report |

See CONTRIBUTIONS.md for detailed tasks.

## Structure
src/ Task1_12.cpp Feature1_12.cpp Task2_12.cpp Feature2_12.cpp Task3_12.cpp Feature3_12.cpp Task4_12.cpp Feature4_12.cpp App_12.cpp Tests_12.cpp
tests/ Tests_12.cpp TEST_CASES.md (at least 3 test cases per module)
docs/ branch notes

## Branches
main, task1, feature1, task2-yousef, feature2, task3, feature3, task4, feature4, app, tests. Each student works on a branch, commits clearly, and opens a pull request to main for review and merging.

## How to Compile
g++ -std=c++17 -Wall src/App_12.cpp -o App_12
Replace App_12 with any file name to compile that task alone, for example:
g++ -std=c++17 -Wall src/Task2_12.cpp -o Task2_12

## How to Run
./App_12
Menu: 1 Valid/Invalid argument, 2 Boolean equivalence, 3 Affine cipher, 4 GCD, 0 Exit.
Operators: & AND, | OR, > implication, = biconditional, ~ or ! NOT, parentheses supported.
On Windows run App_12.exe instead.

## How to Run Tests
g++ -std=c++17 -Wall tests/Tests_12.cpp -o Tests_12
./Tests_12
Expected: 24 passed, 0 failed. Test cases per module are listed in tests/TEST_CASES.md.
