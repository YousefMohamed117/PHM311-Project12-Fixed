# PHM311 Project 12

Discrete Mathematics group project (Group 12). Simple C++17 programs for logic, Boolean expressions, affine cipher, GCD, and related tasks.

## Project structure

```
phm311-fixed/
  README.md
  CONTRIBUTIONS.md
  src/
    App_12.cpp
    Tests_12.cpp
```

Other task files live in `src/` as added by the team (for example Task1, Task2, Task3, Task4 and their feature files, following the naming agreed by the group).

- `src/App_12.cpp` — integrated menu application combining the main tasks in one program.
- `src/Tests_12.cpp` — automated tests. Prints PASS/FAIL per test and a summary, and exits with a nonzero code if any test fails.
- `CONTRIBUTIONS.md` — who did what. Fill in your row and the detailed tasks section.

## Branch plan

- `main` — final, working version only. Merge into `main` only after the code compiles and tests pass.
- `task1` — Task 1 work.
- `feature1` — extra feature for Task 1.
- `task2-yousef` — Task 2 work (Yousef).
- `feature2` — extra feature for Task 2.
- `task3` — Task 3 work.
- `feature3` — extra feature for Task 3.
- `task4` — Task 4 work.
- `feature4` — extra feature for Task 4.
- `app` — integrated menu application (`App_12.cpp`).
- `tests` — automated tests (`Tests_12.cpp`).

Work on your own branch, push it, then open a pull request into `main`. Do not push unfinished or non-compiling code directly to `main`.

## How to compile and run

You need a C++ compiler such as `g++` (C++17).

### Integrated app

From the project folder:

```bash
g++ -std=c++17 -Wall src/App_12.cpp -o App_12
./App_12
```

Menu options:

1. Valid/Invalid argument check — enter the number of premises, each premise, then the conclusion. Operators: `&` AND, `|` OR, `>` implication, `=` biconditional, `~` or `!` NOT. Parentheses are supported. Example premises `A > B` and `A`, conclusion `B` is valid.
2. Boolean equivalence/satisfiable — enter two expressions using `A`, `B`, `C` and the same operators. It prints the truth table and says whether they are equivalent, and whether each is a tautology, satisfiable, or a contradiction.
3. Affine encrypt/decrypt — enter `a` and `b` (with `gcd(a, 26) = 1`), choose encrypt or decrypt, then enter the text.
4. GCD two methods — enter two numbers. It shows the Euclidean algorithm and the subtraction method.
0. Exit.

The menu loops until you choose `0`.

On Windows, run `App_12.exe` instead of `./App_12` if that is the file produced.

### Tests

```bash
g++ -std=c++17 -Wall src/Tests_12.cpp -o Tests_12
./Tests_12
```

Expected result: every test prints `PASS`, then a summary line with `0 failed`. If any test fails, it prints `FAIL` for that test and the program exits with a nonzero code.

The tests cover: the logic evaluator, valid and invalid arguments, Boolean equivalence and satisfiability, affine encrypt/decrypt roundtrip and modular inverse, both GCD methods, the extended Euclid identity, and K-map simplification of minterms 1, 3, 5, 7 to the single literal `C`.

### Individual task files

Compile any single task file the same way, replacing the file and output names:

```bash
g++ -std=c++17 -Wall src/<FileName>.cpp -o <FileName>
./<FileName>
```
