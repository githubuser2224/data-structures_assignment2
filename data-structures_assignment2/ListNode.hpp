#ifndef LISTNODE_HPP
#define LISTNODE_HPP

#include "peque-image-manager/RGBPixelXY.hpp"

// One node of a row of DS B. Like the nodes of the stack it only points to a
// pixel: the pixel objects are shared by all the data structures of stage 1 and
// are deleted by Core, never by a node.
class ListNode
{
    RGBPixelXY* pixel;   // not owned by this node
    ListNode* next;      // nullptr for the last pixel of the row

public:
    ListNode(RGBPixelXY* p_pixel);
    ~ListNode();

    RGBPixelXY* getPixel();
    ListNode* getNext();
    void setNext(ListNode* p_next);
};

#endif // LISTNODE_HPP
