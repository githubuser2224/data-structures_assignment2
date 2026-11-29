#ifndef IMAGELIST_HPP
#define IMAGELIST_HPP

#include "RowList.hpp"

// DS B of the assignment: a list of lists representing the lines of the image
// and the pixels of every line. The outer list holds the rows in the order
// y = 0, 1, 2 ... and every row holds its pixels in the order x = 0, 1, 2 ...
//
// Unlike the rows, the list of lists does own its rows: it deletes them in its
// destructor. The pixels stay untouched, Core deletes those.
class ImageList
{
    RowList* firstRow;   // nullptr while the image list is empty
    RowList* lastRow;    // the row to append behind, so addRow is O(1)
    int numRows;

public:
    ImageList();
    ~ImageList();

    void addRow(RowList* p_row);   // the row must come from new, the list owns it

    RowList* getFirstRow();   // to read B: start here, follow getNextRow()
    int getNumRows();

};

#endif // IMAGELIST_HPP
