#include "TableNode.hpp"

// The node builds its own table with the number of buckets the caller chose.
TableNode::TableNode(int p_bucketCount)
{
    table = new HashTableDS(p_bucketCount);
    next = nullptr;
}

// The table belongs to this node, so it is deleted here. The table itself
// deletes its chains and leaves the pixels alone.
TableNode::~TableNode()
{
    delete table;
    table = nullptr;
}

HashTableDS* TableNode::getTable()
{
    return table;
}

TableNode* TableNode::getNext()
{
    return next;
}

void TableNode::setNext(TableNode* p_next)
{
    next = p_next;
}
