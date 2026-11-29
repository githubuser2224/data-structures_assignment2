#include "ImageList.hpp"

ImageList::ImageList()
{
    firstRow = nullptr;
    lastRow = nullptr;
    numRows = 0;
}

// Deletes the rows it owns. Every row deletes its own nodes, and the pixels
// survive: they belong to Core.
ImageList::~ImageList()
{
    RowList* walker = firstRow;

    while (walker != nullptr)
    {
        RowList* oldRow = walker;

        walker = walker->getNextRow();
        delete oldRow;
    }
}

void ImageList::addRow(RowList* p_row)
{
    if (firstRow == nullptr)
    {
        firstRow = p_row;
    }
    else
    {
        lastRow->setNextRow(p_row);
    }

    lastRow = p_row;
    numRows++;
}

RowList* ImageList::getFirstRow()
{
    return firstRow;
}

int ImageList::getNumRows()
{
    return numRows;
}
