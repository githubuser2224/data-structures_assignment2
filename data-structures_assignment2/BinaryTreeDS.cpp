#include "BinaryTreeDS.hpp"

BinaryTreeDS::BinaryTreeDS()
{
    root = nullptr;
    nodeCount = 0;
    treeHeight = 0;
}

BinaryTreeDS::~BinaryTreeDS()
{
    clear();
}

// The order of the tree. x decides; when two pixels share it, y decides. Two
// pixels of the same image never have both coordinates equal, so one of the two
// comparisons always gives an answer.
bool BinaryTreeDS::comesBefore(RGBPixelXY* p_pixel, RGBPixelXY* p_other)
{
    bool result = false;

    if (p_pixel->getX() < p_other->getX())
    {
        result = true;
    }
    else if (p_pixel->getX() == p_other->getX() && p_pixel->getY() < p_other->getY())
    {
        result = true;
    }

    return result;
}

// Walks down from a node to the left as far as possible. Used to find the first
// pixel of a walk in order.
TreeNode* BinaryTreeDS::leftmostOf(TreeNode* p_node)
{
    TreeNode* walker = p_node;

    while (walker != nullptr && walker->getLeft() != nullptr)
    {
        walker = walker->getLeft();
    }

    return walker;
}

// Ordinary insertion into a search tree, without recursion: walk down until the
// place is free, hang the new node there and remember how deep it went, which
// keeps the height of the tree up to date without ever measuring it again.
void BinaryTreeDS::insert(RGBPixelXY* p_pixel)
{
    if (p_pixel != nullptr)
    {
        if (root == nullptr)
        {
            root = new TreeNode(p_pixel, nullptr);
            nodeCount = 1;
            treeHeight = 1;
        }
        else
        {
            TreeNode* walker = root;
            bool placed = false;
            int depth = 1;

            while (!placed)
            {
                depth++;

                if (comesBefore(p_pixel, walker->getPixel()))
                {
                    if (walker->getLeft() == nullptr)
                    {
                        walker->setLeft(new TreeNode(p_pixel, walker));
                        placed = true;
                    }
                    else
                    {
                        walker = walker->getLeft();
                    }
                }
                else
                {
                    if (walker->getRight() == nullptr)
                    {
                        walker->setRight(new TreeNode(p_pixel, walker));
                        placed = true;
                    }
                    else
                    {
                        walker = walker->getRight();
                    }
                }
            }

            nodeCount++;

            if (depth > treeHeight)
            {
                treeHeight = depth;
            }
        }
    }
}

// Empties the tree without recursion. It always walks down to a node that has
// no children left, deletes it, unhooks it from its parent and continues there.
// A recursive version would need one stack frame per level, and this tree can
// be hundreds of thousands of levels deep.
void BinaryTreeDS::clear()
{
    TreeNode* walker = root;

    while (walker != nullptr)
    {
        if (walker->getLeft() != nullptr)
        {
            walker = walker->getLeft();
        }
        else if (walker->getRight() != nullptr)
        {
            walker = walker->getRight();
        }
        else
        {
            TreeNode* parent = walker->getParent();

            if (parent != nullptr)
            {
                if (parent->getLeft() == walker)
                {
                    parent->setLeft(nullptr);
                }
                else
                {
                    parent->setRight(nullptr);
                }
            }

            delete walker;
            walker = parent;
        }
    }

    root = nullptr;
    nodeCount = 0;
    treeHeight = 0;
}

bool BinaryTreeDS::isEmpty()
{
    return root == nullptr;
}

long long BinaryTreeDS::getSize()
{
    return nodeCount;
}

int BinaryTreeDS::getHeight()
{
    return treeHeight;
}

TreeNode* BinaryTreeDS::getRoot()
{
    return root;
}

// The first node of a walk in order: the one furthest to the left.
TreeNode* BinaryTreeDS::getFirstInOrder()
{
    return leftmostOf(root);
}

// The node that follows in order. Either the leftmost node of the right
// subtree, or, when there is none, the first parent the walk comes to from the
// left. The parent pointers make that possible without recursion and without a
// stack of our own.
TreeNode* BinaryTreeDS::getNextInOrder(TreeNode* p_node)
{
    TreeNode* result = nullptr;

    if (p_node != nullptr)
    {
        if (p_node->getRight() != nullptr)
        {
            result = leftmostOf(p_node->getRight());
        }
        else
        {
            TreeNode* walker = p_node;
            TreeNode* parent = p_node->getParent();

            while (parent != nullptr && parent->getRight() == walker)
            {
                walker = parent;
                parent = parent->getParent();
            }

            result = parent;
        }
    }

    return result;
}
