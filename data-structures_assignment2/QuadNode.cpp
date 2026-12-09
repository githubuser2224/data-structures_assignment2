#include "QuadNode.hpp"

QuadNode::QuadNode(unsigned int p_x, unsigned int p_y,
                   unsigned int p_width, unsigned int p_height)
    : x(p_x), y(p_y), width(p_width), height(p_height)
{
}

unsigned int QuadNode::getX() const
{
    return x;
}

unsigned int QuadNode::getY() const
{
    return y;
}

unsigned int QuadNode::getWidth() const
{
    return width;
}

unsigned int QuadNode::getHeight() const
{
    return height;
}

QuadNode* QuadNode::getChild(int p_index) const
{
    return p_index >= 0 && p_index < 4 ? children[p_index].get() : nullptr;
}

void QuadNode::split()
{
    const unsigned int left = width / 2;
    const unsigned int top = height / 2;

    // Give the extra column or row to the right or bottom if the size is odd.
    const unsigned int right = width - left;
    const unsigned int bottom = height - top;

    children[0].reset(new QuadNode(x, y, left, top));
    children[1].reset(new QuadNode(x + left, y, right, top));
    children[2].reset(new QuadNode(x, y + top, left, bottom));
    children[3].reset(new QuadNode(x + left, y + top, right, bottom));
}

QuadNode* QuadNode::childFor(unsigned int p_x, unsigned int p_y) const
{
    const int column = p_x < x + width / 2 ? 0 : 1;
    const int row = p_y < y + height / 2 ? 0 : 1;

    return getChild(row * 2 + column);
}
// The BMP library frees exported buffers with std::free.
bool QuadNode::allocatePixels()
{
    const std::size_t count = static_cast<std::size_t>(width) * height;
    pixels.reset(static_cast<unsigned char*>(std::calloc(count, 3)));
    return pixels != nullptr;
}

unsigned char* QuadNode::getPixels() const
{
    return pixels.get();
}

unsigned char* QuadNode::releasePixels()
{
    return pixels.release();
}