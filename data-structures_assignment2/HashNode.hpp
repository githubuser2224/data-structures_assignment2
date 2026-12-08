#ifndef HASHNODE_HPP
#define HASHNODE_HPP

#include "peque-image-manager/RGBPixelXY.hpp"

// One node of a chain of a hash table. Like the nodes of the stack and of the
// list it only points to a pixel: the pixel objects are shared by all the data
// structures of stage 1 and are deleted by Core, never by a node.
class HashNode
{
    RGBPixelXY* pixel;   // not owned by this node
    HashNode* next;      // next node of the same chain, nullptr at its end

public:
    HashNode(RGBPixelXY* p_pixel);
    ~HashNode();

    RGBPixelXY* getPixel();
    HashNode* getNext();
    void setNext(HashNode* p_next);
};

#endif // HASHNODE_HPP
