#include "HashNode.hpp"

HashNode::HashNode(RGBPixelXY* p_pixel)
{
    pixel = p_pixel;
    next = nullptr;
}

// Empty on purpose: a node owns neither its pixel nor the node after it.
HashNode::~HashNode()
{
}

RGBPixelXY* HashNode::getPixel()
{
    return pixel;
}

HashNode* HashNode::getNext()
{
    return next;
}

void HashNode::setNext(HashNode* p_next)
{
    next = p_next;
}
