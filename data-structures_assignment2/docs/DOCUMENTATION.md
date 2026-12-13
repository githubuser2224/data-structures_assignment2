# Data Structures — Lab Assignment 2

**Universidad de Alcalá, Fall 2026 — group G3**

| Member | Student ID |
| --- | --- |
| Kaito Snezhko | 52407400 |
| Ana Gasperov | 116931401 |

Lecturer: José María Gutiérrez Martínez. Written 13 December 2026.

The program loads a 24-bit BMP image, stores every pixel in four data structures at the
same time, and then offers a menu that asks the same question of each one and measures how
long the answer takes.

---

## 1. Analysis

### 1.1 Data flow

- **User → program**: the name of a BMP image, later the menu option and three colour
  components. Every input is checked and asked again when it is wrong.
- **File → program**: the library provided for the course reads the file and returns the
  width, the height and a block of three bytes per pixel, in the order blue, green, red,
  with the first row at the bottom of the image.
- **Program → structures**: every pixel of that block becomes one object with its colour
  and its coordinates, and all four structures store a pointer to it.
- **Structures → program**: the menu reads them; option 2 builds the tree T out of DS C and
  option 3 builds a quad tree out of DS B.
- **Program → user**: every result together with the time it took, in nanoseconds.
- **Program → files**: the sixteen leaf images of the quad tree, each as its own BMP.

### 1.2 The structures

| DS | Type | What it holds | Key |
| --- | --- | --- | --- |
| A | stack | every pixel, pushed row by row in reading order | — |
| B | list of lists | one list per row, the pixels of that row inside | — |
| C | list of hash tables | one table per row of the image | sum R+G+B, 127 buckets |
| D | hash table | every pixel of the image in one table | sum R+G+B, 769 buckets |
| T | binary search tree | the pixels menu option 2 finds; kept afterwards | x, then y |

All of them are written by us, with nodes and pointers. No container of the standard
library is used anywhere.

### 1.3 Test images

| File | Size | Why it is there |
| --- | --- | --- |
| `pad-test-150x100.bmp` | 150 × 100 | width not a multiple of 4; red left and blue right column prove the padding fix |
| `small.bmp` | 800 × 800 | much black, so one chain of DS D holds 246,738 pixels |
| `mid.bmp` | 1108 × 1108 | a photograph, 766 of the 769 buckets in use |
| `odd-801x533.bmp` | 801 × 533 | padding at another size, and a gradient so almost every sum R+G+B occurs |

### 1.4 Our decisions

- **A BMP stores its first row at the bottom**, so the row y = 0 is the bottom row and the
  stack A holds it first.
- **One pixel object per point of the image.** Copying it into every structure would
  multiply the memory by four without adding information.
- **Only the stack A deletes the pixels**, at the end of the program. It holds every pixel
  exactly once and no operation empties it. A structure deletes its own nodes and never a
  pixel.
- **The search criterion is the sum R+G+B**, in menu option 1 and 2 — confirmed by the
  lecturer on 30 November.
- **The tree creation is measured as total time and average per insertion** — also
  confirmed by him on that day; the sentence in the statement is cut off there.
- **769 buckets for DS D**: the first prime above the 766 possible sums, so the remainder of
  the division is the key itself and two different sums never share a bucket.
- **127 buckets per row for DS C**: a row holds as many pixels as the image is wide, so 769
  per row would be nearly empty and the list would carry unused pointers by the hundred
  thousand.
- **Order inside a bucket is the insertion order**, because menu option 1 has to report the
  *first* pixel of a structure.
- **The tree T is not balanced**, because the statement asks for an ordered binary tree and
  nothing more. Its height is printed, so the effect is visible instead of hidden.
- **An odd side of the quad tree**: 150 pixels become 37 and 38; the left and upper half
  take the smaller part.

---

## 2. Design

### 2.1 In memory

- **A** is one pointer to the top node. Every node has a pixel pointer and a pointer to the
  node below it.
- **B** has a pointer to the first and the last row. A row has its first node, its last
  node, its size and a pointer to the next row — so a row is at the same time the node of
  the outer list, and no second node class is needed.
- **The hash table** is two arrays of the chosen size, one with the first node of every
  chain and one with the last, so inserting is O(1) and the chain keeps its order.
- **C** is a list of such tables, one node per row, each node owning its table.
- **T** has a pointer to the root; every node has a pixel, a left, a right and a parent.
  The parent pointer is what makes the walk and the clearing possible without recursion.

### 2.2 The classes

`Core` controls everything and is the only place with `cin`, `cout` and file access.
`Chrono` measures nanoseconds. Then one node class and one structure class per DS:
`StackNode`/`StackDS`, `ListNode`/`RowList`/`ImageList`, `HashNode`/`HashTableDS`,
`TableNode`/`TableListDS`, `TreeNode`/`BinaryTreeDS`, `QuadNode`/`QuadTreeDS`. The library
of the course contributes `TinyImageJM` and `RGBPixelXY`.

### 2.3 What the program does

Stage 1 runs by itself once the file name is given: load the image, create the pixels, fill
A, B, C and D, print how long each one took. Stage 2 repeats until the user exits:

1. **Search** — R, G and B, then the first pixel with that sum in all four structures, each
   timed on its own.
2. **Search in C** — all pixels of that sum, row by row, inserted into the tree T by x and
   then y; the tree is printed and kept.
3. **Quadrant export** — the quad tree with four children per node, two levels, and the
   sixteen leaf images written as BMP files.
4. **Exit** — all allocated memory is released.

---

## 3. Implementation

### 3.1 Files

`main.cpp` creates one object. `Core.hpp/.cpp` holds the program. Every structure has its
own pair of files, every `.cpp` includes only its own `.hpp`, and the library lives in
`peque-image-manager/`. The dependencies form a line: a node knows the pixel, a structure
knows its node, `Core` knows the structures, and nothing knows `Core`.

### 3.2 The difficult parts

**The bug in the library.** The row padding was calculated before the width had been read,
so it was always zero and every image whose width is not a multiple of four was read
shifted. It is now calculated after the width, and `(4 − (width·3) mod 4) mod 4` is the
same value as `width mod 4`. We built `pad-test-150x100.bmp` to prove it: with the original
library 99 of its 100 rows are wrong, with ours none.

**Filling B out of A without copying.** A stack can only be read at its top. The pixels are
moved to a temporary stack, which turns the order around, and reading that back gives them
in reading order: each one goes into its row of B and at the same time back onto A. 2·N
pops and 2·N pushes, so still O(N), and not one new pixel.

**Deleting every pixel exactly once.** Four structures point at the same objects, so only
one may delete them. That is the stack A, at exit. Every run ends with zero leaks.

**Two kinds of collision.** Pixels of the same sum share a chain — that is the data. In DS
C two different sums can share a bucket as well, because 127 is smaller than 766, so every
search compares the real sum again instead of trusting the bucket.

**A tree that is really a chain.** The pixels arrive sorted, so T degenerates; a frequent
sum in `small.bmp` gives 246,738 of them. Insertion, the walk in order and the clearing are
therefore iterative, over the parent pointers. Tested with a chain of 200,000 nodes.

**Writing the leaf images twice.** The library refuses to overwrite a file, so the second
run of menu option 3 saved nothing. Each output file of an earlier run is now removed
first.

---

## 4. Review

### 4.1 Running time

N = pixels, R = rows, k = the chain that is walked, M = pixels found.

| Functionality | Big-O | Measured |
| --- | --- | --- |
| Reading the pixels, no structure | O(N) | 16 ns per pixel |
| Building A | O(N) | 33 ns per pixel |
| Building B | O(N) | 54 ns per pixel |
| Building C | O(N) | 16 ns per pixel |
| Building D | O(N) | 13 ns per pixel |
| Search in A | O(N) | 77 µs |
| Search in B | O(N) | 78 µs |
| Search in C | O(R + k) | 2.2 µs |
| **Search in D** | **O(1 + k)** | **42 ns** |
| Tree T, 239 matches | O(M · h) | 30 µs total, 125 ns per insertion, height 23 |
| Tree T, 246,738 matches | O(M · h) | 709 ms total, 2,874 ns per insertion, height 1,017 |
| Quad tree, build and copy | O(N) | 0.42 ms on the test image |
| Quad tree, writing 16 files | — | 1.0 ms |

Build times on the other images, in nanoseconds per pixel for reading, A, B, C and D:
`mid.bmp` 7 / 21 / 46 / 15 / 14, `odd-801x533.bmp` 8 / 50 / 65 / 18 / 15. All of them grow
linearly with the number of pixels.

All of it on `small.bmp` with 640,000 pixels unless written otherwise, debug build without
optimisation. `mid.bmp` with 1,227,664 pixels gives 7, 21, 46, 15 and 14 ns per pixel for
the five build steps, so everything grows linearly with the number of pixels.

The two tree rows are the interesting pair: the same operation costs **23 times more per
insertion** once the tree degenerates.

### 4.2 What we would improve

- **A balanced tree** (AVL) would turn the worst case of T from 1,017 levels into about 18.
- **Smaller nodes.** Four structures over the same image mean four sets of nodes, and for
  large images that dominates the memory.
- **A key that fits the data.** R+G+B is prescribed; in an image with much black it puts
  246,738 pixels into one chain. How well a table works depends on the data, not only on
  its size: the longest chain of DS C is 18 pixels on `odd-801x533.bmp`, where a gradient
  spreads the sums, and 552 on `small.bmp`, where whole areas share one colour. DS D fills
  764 of its 769 buckets on the first image and 491 on the second.
- **One pass instead of four.** Each structure is filled in its own walk. One walk would
  save three, but then the build times could not be compared, and the statement asks for
  them.

### 4.3 Dynamic or static

Everything is built with pointers, because the size of the image is only known once the
user has named the file: our test images range from 15,000 to 1.2 million pixels. A static
structure would have to be dimensioned for the largest image and would still fail for a
bigger one.

The hash table is both at once, and that is the point of it: the bucket array is static and
chosen in advance, which is what makes the access constant, while the chains grow with the
data.

---

## 5. References

- Laboratory Assignments, Data Structures, Fall 2026, Universidad de Alcalá — statement,
  Addendum A (efficiency) and Addendum B (quality of code).
- J. M. Gutiérrez Martínez, *Ass2_ImageFile* — the BMP library of the course,
  github.com/josemgut/Ass2_ImageFile, based on TinyImage by Charles Dong.
- Windows bitmap file format — es.wikipedia.org/wiki/Windows_bitmap
- Messages from the lecturer on Blackboard, 30 November 2026.
