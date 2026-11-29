#include "ListNode.hpp"

ListNode::ListNode(RGBPixelXY* p_pixel)
{
    pixel = p_pixel;
    next = nullptr;
}

// Empty on purpose: a node owns neither its pixel nor the node after it.
ListNode::~ListNode()
{
}

RGBPixelXY* ListNode::getPixel()
{
    return pixel;
}

ListNode* ListNode::getNext()
{
    return next;
}

void ListNode::setNext(ListNode* p_next)
{
    next = p_next;
}
