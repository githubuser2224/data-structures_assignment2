#include "TreeNode.hpp"

TreeNode::TreeNode(RGBPixelXY* p_pixel, TreeNode* p_parent)
{
    pixel = p_pixel;
    left = nullptr;
    right = nullptr;
    parent = p_parent;
}

// Empty on purpose: a node owns neither its pixel nor its children. The tree
// deletes the nodes itself, one by one.
TreeNode::~TreeNode()
{
}

RGBPixelXY* TreeNode::getPixel()
{
    return pixel;
}

TreeNode* TreeNode::getLeft()
{
    return left;
}

TreeNode* TreeNode::getRight()
{
    return right;
}

TreeNode* TreeNode::getParent()
{
    return parent;
}

void TreeNode::setLeft(TreeNode* p_node)
{
    left = p_node;
}

void TreeNode::setRight(TreeNode* p_node)
{
    right = p_node;
}
