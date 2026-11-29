#ifndef ROWLIST_HPP
#define ROWLIST_HPP

#include "ListNode.hpp"

// One row of DS B: the pixels of that row of the image, in the order x = 0, 1,
// 2 ... The row keeps a pointer to its last node, so appending a pixel is O(1)
// instead of walking the whole row for every insertion.
//
// The row also points to the next row. That way the list of lists does not need
// a second node class: a row is itself the node of the outer list. The
// adaptation is written down in the documentation.
//
// The row owns its nodes and deletes them, never the pixels.
class RowList
{
    ListNode* first;    // nullptr while the row is empty
    ListNode* last;     // the node to append behind
    int size;           // pixels in this row
    RowList* nextRow;   // the next row of the image, nullptr for the last one

public:
    RowList();
    ~RowList();

    void insertEnd(RGBPixelXY* p_pixel);   // appends at the end, O(1)

    ListNode* getFirstNode();   // to read the row: start here, follow getNext()
    int getSize();
    bool isEmpty();

    RowList* getNextRow();
    void setNextRow(RowList* p_nextRow);
};

#endif // ROWLIST_HPP
