#include "RowList.hpp"

RowList::RowList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
    nextRow = nullptr;
}

// Deletes the nodes of this row, never the pixels and never the next row: the
// list of lists walks the rows itself.
RowList::~RowList()
{
    ListNode* walker = first;

    while (walker != nullptr)
    {
        ListNode* oldNode = walker;

        walker = walker->getNext();
        delete oldNode;
    }
}

// Appends behind the last node. With the last pointer this costs the same for
// the first and for the millionth pixel, so filling a row of W pixels is O(W)
// in total and not O(W^2).
void RowList::insertEnd(RGBPixelXY* p_pixel)
{
    ListNode* newNode = new ListNode(p_pixel);

    if (first == nullptr)
    {
        first = newNode;
    }
    else
    {
        last->setNext(newNode);
    }

    last = newNode;
    size++;
}

ListNode* RowList::getFirstNode()
{
    return first;
}

int RowList::getSize()
{
    return size;
}

bool RowList::isEmpty()
{
    return first == nullptr;
}

RowList* RowList::getNextRow()
{
    return nextRow;
}

void RowList::setNextRow(RowList* p_nextRow)
{
    nextRow = p_nextRow;
}
