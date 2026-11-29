# Progress log

Last updated: **29 November 2026**. Newest day on top.

## 29 November 2026 — Kaito

Worked on: build configuration, BMP library, Core, DS A and DS B. Five commits,
`13b5dac` to `aa42f6b`.

### Done

1. **Build configuration** (`13b5dac`) — C++11 and `-Wall -Wextra` on, program runs in the
   project folder. Without C++11 the library of the course does not compile; in the build
   folder the test images are not found. `.clang-format` set to aligned braces,
   `.gitignore` extended, `.gitattributes` added (LF in the repository, so Windows and macOS
   do not fight over line endings).
2. **BMP library of the course** (`7529d83`) — `TinyImageJM` and `RGBPixelXY` imported. Fixed
   one bug: the row padding was calculated before the width was read, so it was always 0 and
   images whose width is not a multiple of 4 were loaded shifted. Both places are marked
   `CHANGED BY OUR GROUP`. Test images added: `small.bmp`, `mid.bmp` and
   `pad-test-150x100.bmp`, which shows the bug (99 of 100 rows wrong without the fix).
3. **Core and Chrono** (`31b2be0`) — `main` only creates one object. `Core` does stage 1
   (ask for the file, validate, load, report) and holds the menu of stage 2. Every `cin` and
   `cout` is in `Core`, never in a data structure. `Chrono` measures nanoseconds.
   `Pixel.hpp` removed, `RGBPixelXY` replaces it.
4. **DS A, the stack** (`e3e576d`) — every pixel, pushed row by row. `push`, `pop`, `top`
   are O(1). One pixel object per point of the image; the stack stores pointers, not copies.
   At exit the stack is emptied and every pixel is deleted exactly once.
5. **DS B, the list of lists** (`aa42f6b`) — rows in the outer list, pixels in
   the rows, appending O(1). B is filled from A and creates no new pixels: a temporary stack
   turns the order around, then every pixel goes into its row of B and back onto A, so A is
   unchanged.
6. **This log** — so that the group and the lecturer can follow the work. It is registered
   in the CodeLite project under `docs`.

### State

Stage 1 has A and B. The menu exists; the three options that need the other structures say
what they wait for. 0 errors, 0 warnings, 0 memory leaks.

`small.bmp`, 640000 pixels: reading only 13 ns/pixel, building A 30 ns, building B 54 ns.

### For the other group member

- `CompilerType`, `DebuggerType` and `OutputFile` in the `.project` are machine dependent and
  currently on macOS values. Change them locally to the Windows ones and do not commit them
  back. The rest of the file works on both systems.
- C++11 has to stay on.
- There is **one** pixel object per point of the image; A, B, C and D hold pointers to the
  same objects. Only the stack A deletes them, at exit. A structure deletes its own nodes,
  never a pixel.
- A new file has to be added to the CodeLite project, otherwise it is not compiled.

### Open

- Student IDs: the names are in the header of `main.cpp`, the numbers are not yet. The
  assignment asks for names **and** IDs on the hand-in document. There is no
  `README.md` in the repository so far.
- DS D (hash table over R+G+B), DS C (one hash table per row), then the table comparing the
  four creation times.
- Already asked the lecturer for menu option 3, and for the measurement that is cut off in the PDF
  ("the tree creation, measuring the total time and ...") - awaiting reply...
- Documentation and presentation. (due 18 dez)
