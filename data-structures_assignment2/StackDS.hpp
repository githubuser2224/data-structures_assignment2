#ifndef STACKDS_HPP
#define STACKDS_HPP

#include "StackNode.hpp"

// DS A of the assignment: a stack holding every pixel of the image, pushed in
// the order the pixels are read, line by line and every pixel of each line.
// LIFO, built only with pointers: both insertion and removal happen at the top,
// which is why push and pop are O(1).
//
// The stack stores pointers to the pixel objects instead of copies, because the
// same pixels are shared with B, C and D. It therefore owns its nodes and
// deletes them, but it never deletes a pixel.
//
// There is no size attribute: the stack is emptied with pop() while it is not
// empty, and whoever needs a count keeps its own, as Core does while it builds
// the stack. No cin and no cout in here, that belongs to Core.
class StackDS
{
    StackNode* topNode;   // nullptr when the stack is empty

public:
    StackDS();
    ~StackDS();

    void push(RGBPixelXY* p_pixel);   // puts a new node on the top
    RGBPixelXY* pop();                // takes the top pixel out and deletes its node
    RGBPixelXY* top();                // reads the top pixel and leaves it there
    bool isEmpty();

    // First pixel with that sum R+G+B, counted from the top of the stack.
    // nullptr when the stack holds no such pixel. The stack is not changed.
    RGBPixelXY* findFirst(int p_sum);
};

#endif // STACKDS_HPP
