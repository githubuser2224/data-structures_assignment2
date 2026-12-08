#include "TableListDS.hpp"

TableListDS::TableListDS()
{
    firstRow = nullptr;
    lastRow = nullptr;
    rowCount = 0;
}

// Deletes the row nodes; every node deletes its own table on the way out.
TableListDS::~TableListDS()
{
    TableNode* walker = firstRow;

    while (walker != nullptr)
    {
        TableNode* oldRow = walker;

        walker = walker->getNext();
        delete oldRow;
    }
}

// Appends a new row at the end and hands its table back, so the caller can fill
// it without the list having to know anything about pixels.
HashTableDS* TableListDS::addRow(int p_bucketCount)
{
    TableNode* newRow = new TableNode(p_bucketCount);

    if (firstRow == nullptr)
    {
        firstRow = newRow;
    }
    else
    {
        lastRow->setNext(newRow);
    }

    lastRow = newRow;
    rowCount++;

    return newRow->getTable();
}

TableNode* TableListDS::getFirstRow()
{
    return firstRow;
}

int TableListDS::getRowCount()
{
    return rowCount;
}

// Walks the rows from the first one and asks every table for the sum. The first
// row that has such a pixel ends the search, which makes the result the first
// pixel of DS C in reading order.
RGBPixelXY* TableListDS::findFirst(int p_sum)
{
    RGBPixelXY* result = nullptr;
    TableNode* walker = firstRow;

    while (walker != nullptr && result == nullptr)
    {
        result = walker->getTable()->findFirst(p_sum);
        walker = walker->getNext();
    }

    return result;
}
