#include "QuadTreeDS.hpp"

bool QuadTreeDS::build(unsigned int p_width, unsigned int p_height)
{
    // Two splits need at least four pixels along each axis.
    const bool built = p_width >= 4 && p_height >= 4;
    std::unique_ptr<QuadNode> newRoot;

    if (built)
    {
        newRoot.reset(new QuadNode(0, 0, p_width, p_height));
        newRoot->split();

        for (int i = 0; i < 4; i++)
        {
            newRoot->getChild(i)->split();
        }
    }

    root.swap(newRoot);

    return built;
}

QuadNode* QuadTreeDS::getRoot() const
{
    return root.get();
}

QuadNode* QuadTreeDS::getLeaf(unsigned int p_x, unsigned int p_y) const
{
    QuadNode* leaf = nullptr;

    if (root && p_x < root->getWidth() && p_y < root->getHeight())
    {
        QuadNode* quadrant = root->childFor(p_x, p_y);
        leaf = quadrant->childFor(p_x, p_y);
    }

    return leaf;
}