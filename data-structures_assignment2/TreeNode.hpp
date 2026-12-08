#ifndef TREENODE_HPP
#define TREENODE_HPP

#include "peque-image-manager/RGBPixelXY.hpp"

// One node of the ordered binary tree DS T. Besides its two children it also
// knows its parent. That costs one pointer per node and it buys two things the
// tree needs: it can be emptied and it can be walked in order without
// recursion. The tree of this program can become a very long chain, because the
// pixels arrive sorted by row, and a recursive walk over such a tree would run
// out of stack.
//
// Like every other node of this program it points to a pixel and owns none.
class TreeNode
{
    RGBPixelXY* pixel;   // not owned by this node
    TreeNode* left;      // pixels that come before this one
    TreeNode* right;     // pixels that come after it
    TreeNode* parent;    // nullptr in the root

public:
    TreeNode(RGBPixelXY* p_pixel, TreeNode* p_parent);
    ~TreeNode();

    RGBPixelXY* getPixel();

    TreeNode* getLeft();
    TreeNode* getRight();
    TreeNode* getParent();

    void setLeft(TreeNode* p_node);
    void setRight(TreeNode* p_node);
};

#endif // TREENODE_HPP
