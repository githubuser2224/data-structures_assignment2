#ifndef CORE_HPP
#define CORE_HPP

#include <cctype>    // tolower()
#include <cstdio>    // remove(), to replace an output file of an earlier run
#include <iomanip>   // setw() for the table of build times
#include <iostream>
#include <string>

#include "Chrono.hpp"
#include "HashTableDS.hpp"
#include "ImageList.hpp"
#include "StackDS.hpp"
#include "TableListDS.hpp"
#include "BinaryTreeDS.hpp"
#include "QuadTreeDS.hpp"
#include "peque-image-manager/RGBPixelXY.hpp"
#include "peque-image-manager/TinyImageJM.hpp"

// Core controls the program. Every cout / cin and every file access lives here
// and never inside a data structure, because the assignment forbids input,
// output and file management inside a DS implementation.
//
// State after sprint 1: stage 1 asks for a BMP, loads it with the library of the
// teacher and reports it, and the menu of stage 2 exists with its four options.
// The data structures A (stack), B (list of lists), C (list of hash tables),
// D (hash table) and the tree T are the next sprints; the menu options that
// need them say so instead of pretending to work.
class Core
{
    std::string fileName;   // what the user typed, for example "small.bmp"
    int width;              // pixels per row, reported by the library
    int height;             // number of rows, reported by the library
    TinyImageJM* image;     // the library object. Core creates it and deletes it.
    StackDS stackA;         // DS A: every pixel, pushed row by row
    long long pixelsInA;    // counted while A is built, the stack keeps no size
    ImageList imageListB;   // DS B: one list per row, the pixels of the row inside
    TableListDS tableListC; // DS C: one hash table per row of the image
    BinaryTreeDS treeT;
    long long pixelsInC;    // counted while C is built
    HashTableDS* hashTableD; // DS D: one hash table with every pixel of the image
    long long pixelsInD;    // counted while D is built

    // the four build times of stage 1 and the pure reading time, all in
    // nanoseconds, kept so that they can be compared in one table
    long long baselineNanos;
    long long buildTimeA;
    long long buildTimeB;
    long long buildTimeC;
    long long buildTimeD;

    // ---- stage 1: image loading ------------------------------------------
    bool askImageAndLoad();                   // asks until a BMP really loads
    bool hasBmpExtension(std::string p_name);  // only BMP images are accepted
    void showImageInfo();
    void scanPixels();                        // baseline measurement, see Core.cpp
    void buildStackA();                       // DS A
    void buildListOfListsB();                 // DS B, filled from A
    void buildListOfTablesC();                // DS C, filled from B
    void buildTableD();                       // DS D, filled from B
    void showBuildTimes();                    // the four times next to each other
    void printTimeRow(std::string p_name, std::string p_what, long long p_nanos);

    // ---- stage 2: menu ----------------------------------------------------
    void showMenu();
    void searchInAllStructures();   // option 1: the same search in A, B, C and D
    RGBPixelXY* findFirstInB(int p_sum);   // B has no search of its own
    void printSearchResult(std::string p_name, RGBPixelXY* p_pixel, long long p_nanos);
    long long buildTreeFromC(int p_sum);
    void printTree();
    void printTreeNode(TreeNode* p_node);
    void searchInListOfTables();    // option 2: needs C, builds the tree T
    void otherOperation();          // option 3: assigned by the teacher
    bool prepareLeafImages(const QuadTreeDS& p_tree);
    bool copyPixelsToLeaves(const QuadTreeDS& p_tree);
    void saveLeafImages(const QuadTreeDS& p_tree);
    // ---- memory ------------------------------------------------------------
    void releasePixels();   // deletes the pixel objects, exactly once each

    // ---- helpers ----------------------------------------------------------
    int askNumber(std::string p_text, int p_min, int p_max);

public:
    Core();
    ~Core();

    void run();
};

#endif // CORE_HPP
