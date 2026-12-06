# Data Structures — Lab Assignment 2

## Option 3 — Export image quadrants

1. Run the program from the folder containing `pad-test-150x100.bmp`.
2. Enter `pad-test-150x100.bmp` as the input file.
3. Choose `3` from the menu.

The program divides the image twice using a quadtree and saves its 16 leaves
as separate BMP files next to the input image. Each filename contains the
leaf's starting coordinates, for example `pad-test-150x100_leaf_0_0.bmp`.

On the first export, the test image produces `Saved BMP files: 16 / 16`.
If an output file already exists, the program skips it.