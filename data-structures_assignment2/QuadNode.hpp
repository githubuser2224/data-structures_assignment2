#ifndef QUADNODE_HPP
#define QUADNODE_HPP

#include <cstdlib>
#include <memory>

class QuadNode
{
    friend class QuadTreeDS;

    unsigned int x;
    unsigned int y;
    unsigned int width;
    unsigned int height;
    std::unique_ptr<QuadNode> children[4];
    std::unique_ptr<unsigned char, decltype(&std::free)> pixels{nullptr, &std::free};

    void split();
    QuadNode* childFor(unsigned int p_x, unsigned int p_y) const;

public:
    QuadNode(unsigned int p_x, unsigned int p_y,
             unsigned int p_width, unsigned int p_height);

    unsigned int getX() const;
    unsigned int getY() const;
    unsigned int getWidth() const;
    unsigned int getHeight() const;
    QuadNode* getChild(int p_index) const;
    bool allocatePixels();
    unsigned char* getPixels() const;
    unsigned char* releasePixels();
};

#endif