#include "StackDS.hpp"

StackDS::StackDS()
{
    topNode = nullptr;
}

// Deletes the nodes of the stack, never the pixels they point to.
StackDS::~StackDS()
{
    while (topNode != nullptr)
    {
        StackNode* oldTop = topNode;

        topNode = topNode->getNext();
        delete oldTop;
    }
}

// The new node points to the old top, so the order of the pixels is kept.
void StackDS::push(RGBPixelXY* p_pixel)
{
    topNode = new StackNode(p_pixel, topNode);
}

// Returns nullptr when the stack is empty, so the caller can stop without
// asking isEmpty() first.
RGBPixelXY* StackDS::pop()
{
    RGBPixelXY* result = nullptr;

    if (topNode != nullptr)
    {
        StackNode* oldTop = topNode;

        result = topNode->getPixel();
        topNode = topNode->getNext();
        delete oldTop;
    }

    return result;
}

RGBPixelXY* StackDS::top()
{
    RGBPixelXY* result = nullptr;

    if (topNode != nullptr)
    {
        result = topNode->getPixel();
    }

    return result;
}

bool StackDS::isEmpty()
{
    return topNode == nullptr;
}
