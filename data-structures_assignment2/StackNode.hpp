#ifndef STACKNODE_HPP
#define STACKNODE_HPP

#include "peque-image-manager/RGBPixelXY.hpp"

// One node of DS A. It points to a pixel, it does not contain one: the pixel
// objects are shared by all the data structures of stage 1, so a node must
// never delete the pixel it points to. Deleting the pixels is the job of Core.
class StackNode
{
    RGBPixelXY* pixel;   // not owned by this node
    StackNode* next;     // nullptr for the node at the bottom

public:
    StackNode(RGBPixelXY* p_pixel, StackNode* p_next);
    ~StackNode();

    RGBPixelXY* getPixel();
    StackNode* getNext();
    void setNext(StackNode* p_next);
};

#endif // STACKNODE_HPP
