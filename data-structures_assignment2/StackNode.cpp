#include "StackNode.hpp"

StackNode::StackNode(RGBPixelXY* p_pixel, StackNode* p_next)
{
    pixel = p_pixel;
    next = p_next;
}

// Empty on purpose: the node does not own the pixel and it does not own the
// node behind it. The stack walks the chain and deletes node by node.
StackNode::~StackNode()
{
}

RGBPixelXY* StackNode::getPixel()
{
    return pixel;
}

StackNode* StackNode::getNext()
{
    return next;
}

void StackNode::setNext(StackNode* p_next)
{
    next = p_next;
}
