#ifndef BINARYTREEDS_HPP
#define BINARYTREEDS_HPP

#include "TreeNode.hpp"

// DS T of the assignment: the ordered binary tree that menu option 2 fills with
// the pixels found in DS C. The order criterion is the x coordinate, as the
// statement demands. Two pixels of different rows very often have the same x,
// so the y coordinate decides between them; without that rule the tree would
// have to accept duplicates and the walk in order would not be defined. Two
// pixels can never have the same x and the same y, so the order is total.
//
// The tree is not balanced, because the statement asks for an ordered binary
// tree and nothing more. That has a visible consequence worth knowing: the
// pixels arrive sorted, row by row and inside a row by x, so the tree grows
// into long chains and its height can come close to the number of nodes. The
// height is reported, so the effect can be shown instead of hidden.
//
// Nothing in here prints. Walking the tree in order is offered as two methods,
// getFirstInOrder and getNextInOrder, and whoever walks it decides what to do
// with the pixels. Both work with the parent pointers and use no recursion, so
// even a tree of several hundred thousand nodes in a single chain is safe.
class BinaryTreeDS
{
    TreeNode* root;
    long long nodeCount;
    int treeHeight;        // longest way from the root down, in nodes

    // true when the first pixel belongs before the second one: smaller x, or
    // the same x and a smaller y
    bool comesBefore(RGBPixelXY* p_pixel, RGBPixelXY* p_other);
    TreeNode* leftmostOf(TreeNode* p_node);

public:
    BinaryTreeDS();
    ~BinaryTreeDS();

    void insert(RGBPixelXY* p_pixel);
    void clear();                 // deletes every node, keeps the pixels

    bool isEmpty();
    long long getSize();
    int getHeight();

    TreeNode* getRoot();
    TreeNode* getFirstInOrder();                  // smallest x, then smallest y
    TreeNode* getNextInOrder(TreeNode* p_node);   // nullptr after the last one
};

#endif // BINARYTREEDS_HPP
