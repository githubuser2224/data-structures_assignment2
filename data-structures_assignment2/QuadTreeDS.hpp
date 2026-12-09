#ifndef QUADTREEDS_HPP
#define QUADTREEDS_HPP

#include <memory>
#include "QuadNode.hpp"

class QuadTreeDS
{
    std::unique_ptr<QuadNode> root;

public:
    bool build(unsigned int p_width, unsigned int p_height);
    QuadNode* getRoot() const;
    QuadNode* getLeaf(unsigned int p_x, unsigned int p_y) const;
};

#endif