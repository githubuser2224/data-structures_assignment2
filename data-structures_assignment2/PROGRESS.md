# Progress log

Last updated: **16 December 2026**. Newest day on top.

## 16 December 2026 — Kaito

Worked on: getting the repository ready to be handed in as a ZIP.

### Done

1. **The document explains the structures in words instead of in drawings.** Section 2.1
   now describes DS A, DS B, the hash table of DS C and DS D, DS T and the quad tree one
   after the other: what the structure itself holds, what one node holds, where a walk
   starts and how it steps on. Section 2.2 lists the four use cases and says why three of
   them need a loaded image, 2.3 says which class owns and deletes what and which only
   points at a pixel, and 3.1 says in which direction the includes point. The eight
   drawings that were there before are gone, and so is the folder that held them.
2. **The slides in the repository** — `docs/Presentation-Assignment2.pptx`, fourteen
   slides with the speaker notes and the page number on each one. The two slides that
   carried a drawing now carry a table with the same content.
3. **README as the cover of the hand-in** — the address of the repository and a table
   that says where the code, the document and the presentation are. One sentence about
   menu option 3 was wrong since the option became repeatable: an output file of an
   earlier run is replaced, not skipped.
4. **Checked the ZIP** — built the archive of the tracked files exactly as GitHub
   serves it, unpacked it in an empty folder and built the program there: no warnings,
   and the menu runs. Well below the 100 MB that Blackboard takes.

### State

The repository holds everything that is handed in except the two PDF exports.

### Open

- Export `docs/Documentation-Assignment2.pdf` and `docs/Presentation-Assignment2.pdf`,
  and hand the ZIP in by **18 December, 11:00**. One attempt only.
- Invite the GitHub user `josemgut` to the repository. Only the owner can do that.
- Presentation the same day at 12:00 in the lab, both of us for the same amount of time.

---

## 13 December 2026 — Kaito

Worked on: the last three things the check turned up before the hand-in.

### Done

1. **Tree output limited** (`c968438`) — `printTree` listed one line per node. A frequent
   sum fills T with hundreds of thousands of pixels: `small.bmp` with the sum 0 produced
   246812 lines and buried every other number. Now the root, the height, the first 20 nodes
   in order and a count of the rest: 95 lines.
2. **Menu option 3 repeatable and measured** (`8439577`) — the library refuses to write a
   file that already exists, so a second run saved nothing and said "0 / 16". Every output
   file of an earlier run is removed first. The quad tree is now timed like A, B, C and D,
   and writing the sixteen files is timed apart, because file access is not work of the
   structure.
3. **Names, IDs and group** — in the header of `main.cpp` and at the top of the README.

### State

Everything the statement asks for runs. Build with `-Wall -Wextra`: 0 errors, 0 warnings.
A full run over all four menu options: 0 memory leaks. All rules of the feedback sheet
checked by hand: one function, one return per method, no globals, no STL containers, no
input or output in a data structure, every `.cpp` includes only its own `.hpp`, every file
registered in the CodeLite project.

### Open at the time

- Documentation and presentation as PDF, in the ZIP, by **18 December, 11:00**.
- The box diagram of the quad tree was still missing from the document.

---

## 9 December 2026 — Ana

Worked on: menu option 2 and the shape of menu option 3. Eight commits, `57cf622` to
`1596c69`.

### Done

1. **Tree T built from DS C** (`57cf622`) — menu option 2 asks for R, G and B, collects all
   pixels of that sum from C row by row, inserts them into the tree one by one and reports
   the number of pixels, the total insertion time and the average per insertion, which is
   what the lecturer confirmed on 30 November. The tree is kept until the option is used
   again.
2. **QuadNode and QuadTreeDS** (`45a3a3b`, `8a08151`) — the quad tree of menu option 3 moved
   out of `Core` into two classes of its own, and `otherOperation` was split into separate
   methods. That removed the two free functions and the several `return` per method, which
   the feedback sheet asks about.
3. **README and housekeeping** (`db956f7`, `d388977`, `1596c69`) — build and run
   instructions for Windows and macOS, what each menu option prints, the table of test
   images, and the generated `_leaf_` files added to `.gitignore`.

### State

All four menu options work. Menu option 2 prints the tree, menu option 3 writes the sixteen
leaf images.

---

## 30 November to 6 December 2026 — Ana

Worked on: menu option 3, the operation the lecturer assigned to our group. Six commits,
`c8f3d14` to `54fa59b`.

### Done

1. **Pixels per quadrant** (`c8f3d14`) — the first step: walk DS B and count how many pixels
   fall into each quarter of the image. That is the split rule the quad tree needs.
2. **The tree itself** (`52acc21`, `ee809a3`) — a node with four children, cut through the
   middle vertically and horizontally, two levels below the root, so sixteen leaves.
3. **Pixels into the leaves** (`f7b742e`) — every pixel of DS B copied into the leaf image
   it belongs to. No pixel is created twice; the leaves use the memory of the library.
4. **Export** (`b59806d`) — each leaf written as its own BMP file, named after the position
   of the leaf.
5. **README** (`b272774`, `ac2fdef`, `54fa59b`) — how to run menu option 3.

### State

15000 of 15000 pixels copied on the test image, 16 BMP files written, no leaks. An odd side
is split correctly: 150 pixels become 37 and 38 per quarter.

---

## 8 December 2026 — Kaito

Worked on: the hash tables, DS C and DS D, the comparison of the build times, menu option 1
and the tree class. Six commits, `157cdf3` to `d96f26c`.

### Done

1. **Hash table** (`157cdf3`) — `HashNode` and `HashTableDS`. Key is the sum R+G+B, a value
   from 0 to 765. Collisions are chained and every chain keeps a pointer to its last node,
   so inserting is O(1) and the chain stays in reading order.
2. **DS D** (`c4e8b0c`) — one table of **769 buckets** for the whole image. 769 is the first
   prime above 766, so the remainder of the division is the key itself and two different
   sums never share a bucket.
3. **DS C** (`0538266`) — a list of hash tables, one per row, **127 buckets** each. A row
   holds as many pixels as the image is wide, so 769 per row would be nearly empty.
4. **Build times in one table** (`b548e34`) — the four structures and the pure reading time
   side by side. C and D are cheaper than A, because A also pays for creating the pixel
   objects.
5. **Menu option 1** (`52d0ccb`) — the same search in all four structures, each timed
   separately.
6. **DS T** (`d96f26c`) — `TreeNode` and `BinaryTreeDS`, ordered by x and then y. No
   recursion anywhere: the pixels arrive sorted, so the tree can become one long chain, and
   a recursive walk would run out of stack. Tested with a chain of 200000 nodes.

### State

Stage 1 complete with all four structures and all build times. Menu option 1 finished.

---

## 29 November 2026 — Kaito

Worked on: build configuration, BMP library, Core, DS A and DS B. Six commits,
`13b5dac` to `5f0c4b8`.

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
6. **This log** (`5f0c4b8`) — so that the group and the lecturer can follow the work.

### State

Stage 1 has A and B. 0 errors, 0 warnings, 0 memory leaks.
`small.bmp`, 640000 pixels: reading only 13 ns/pixel, building A 30 ns, building B 54 ns.
