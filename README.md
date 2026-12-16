# CSE106 — Custom C Header Files for Number Theory and Graph Theory

## Files
- `numberTheory.h`, `numberTheory.c`: GCD, primality, permutations and combinations.
- `graphTheory.h`, `graphTheory.c`: random edge lists, adjacency matrices and degree printing.
- `main.c`: test driver for all seven library functions.

## Build and run
```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c numberTheory.c graphTheory.c -o cse106_project
./cse106_project
```
On Windows with MinGW:
```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c numberTheory.c graphTheory.c -o cse106_project.exe
cse106_project.exe
```

Edit the student name, ID and section printed near the beginning of `main.c` before taking screenshots.

## Memory
Both graph functions return dynamically allocated row-based 2D arrays. Free each row, then the outer pointer. For an edge list, free exactly `E` rows; for an adjacency matrix, free exactly `N` rows.

## Randomness
The application seeds the C pseudo-random generator once using `srand((unsigned int)time(NULL))`. Do not seed it repeatedly between graph calls.


## Run directly in Code::Blocks
1. Extract the ZIP.
2. Open `CSE106_Project.cbp` in Code::Blocks.
3. Press **F9** (Build and Run).
4. Edit the student identity line in `main.c` before creating your submission screenshots.

Open the `.cbp` project rather than opening only `main.c`; the project includes all three `.c` files and both headers.
