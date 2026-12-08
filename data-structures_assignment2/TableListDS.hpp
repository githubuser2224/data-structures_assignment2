#ifndef TABLELISTDS_HPP
#define TABLELISTDS_HPP

#include "TableNode.hpp"

// DS C of the assignment: a list of hash tables. The list holds the rows of the
// image in the order y = 0, 1, 2 ... and every row keeps its pixels in a hash
// table whose key is the sum R+G+B.
//
// It is the same ADT as the hash table of DS D, used a second time with a
// smaller size: a row holds far fewer pixels than the whole image, so a table
// of 769 buckets per row would be mostly empty. The size is given to addRow by
// the caller and justified in the documentation.
//
// The list keeps a pointer to its last node, so adding a row is O(1). It owns
// its nodes, every node owns its table, and no one here owns a pixel.
class TableListDS
{
    TableNode* firstRow;   // nullptr while the list is empty
    TableNode* lastRow;    // the row to append behind
    int rowCount;

public:
    TableListDS();
    ~TableListDS();

    HashTableDS* addRow(int p_bucketCount);  // appends a row and returns its table

    TableNode* getFirstRow();   // to read C: start here and follow getNext()
    int getRowCount();

    // First pixel with that sum, searching the rows in order and every row with
    // its own table. This is what menu option 1 asks of DS C.
    RGBPixelXY* findFirst(int p_sum);
};

#endif // TABLELISTDS_HPP
