#ifndef TABLENODE_HPP
#define TABLENODE_HPP

#include "HashTableDS.hpp"

// One node of DS C: it stands for one row of the image and holds the hash table
// of that row, plus the pointer to the next row.
//
// Unlike the nodes of the other structures this node does own something: its
// table. No one else points to it, so the node creates it and deletes it. It
// still never owns a pixel; the pixels belong to Core.
class TableNode
{
    HashTableDS* table;   // the hash table of this row, owned by the node
    TableNode* next;      // the next row, nullptr for the last one

public:
    TableNode(int p_bucketCount);
    ~TableNode();

    HashTableDS* getTable();
    TableNode* getNext();
    void setNext(TableNode* p_next);
};

#endif // TABLENODE_HPP
