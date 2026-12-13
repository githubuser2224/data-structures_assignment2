# Data Structures — Lab Assignment 2

**Universidad de Alcalá, Fall 2026 — group G3**

| Member | Student ID |
| --- | --- |
| Kaito Snezhko | 52407400 |
| Ana Gasperov | 116931401 |

Lecturer: José María Gutiérrez Martínez.

This C++ program loads a 24-bit BMP image and stores its pixels in four data
structures: a stack (A), a list of row lists (B), a list of per-row hash
tables (C), and one hash table for the entire image (D).

At startup, it reports how long it takes to read the image and build each
structure, both in total and per pixel.

## Build and run

In CodeLite, open `data-structures_assignment2.workspace`, then build and run
the project. To build from a terminal, start in the repository root and use
the commands for your system.

### Windows (Command Prompt)

```cmd
cd data-structures_assignment2
powershell -NoProfile -Command "$sources = (Get-ChildItem -Path '.\*.cpp', '.\peque-image-manager\*.cpp' -File).FullName; clang++ -std=c++11 -Wall -Wextra $sources -o ..\assignment2.exe; exit $LASTEXITCODE" && ..\assignment2.exe
```

### macOS (Terminal)

```sh
cd data-structures_assignment2
clang++ -std=c++11 -Wall -Wextra *.cpp peque-image-manager/*.cpp -o assignment2 && ./assignment2
```

Enter a BMP filename at the prompt.

## Menu options

1. **Search A, B, C and D.** Enter R, G and B values from 0 to 255. Each
   structure reports its first pixel with the same `R+G+B` sum and the time
   it took to find it.
2. **Build binary tree T.** Find every pixel in C with the requested
   `R+G+B` sum. The tree is ordered by `x`, with `y` breaking ties.
   The program prints the tree, the total insertion time, and the average
   time per insertion.
3. **Export image quadrants.** Split the image twice using a quadtree
   and save its 16 leaves as separate BMP files. Each filename contains
   the leaf's starting coordinates, for example
   `pad-test-150x100_leaf_0_0.bmp`. Existing output files are skipped.
4. **Exit.**

## Test images

| File | Dimensions |
| --- | --- |
| `pad-test-150x100.bmp` | 150 × 100 |
| `small.bmp` | 800 × 800 |
| `mid.bmp` | 1108 × 1108 |
| `odd-801x533.bmp` | 801 × 533 — the width is not a multiple of 4, so every row is padded |

For a quick check, load `pad-test-150x100.bmp`. With option 2, enter `10`,
`20` and `90` to get `Tree pixels: 148`. With option 3, expect
`Pixels copied to leaves: 15000 / 15000` and, on a fresh export,
`Saved BMP files: 16 / 16`.