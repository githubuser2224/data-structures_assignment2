#ifndef HASHTABLEDS_HPP
#define HASHTABLEDS_HPP

#include "HashNode.hpp"

// A hash table of pixels, used twice in this program: DS D holds every pixel of
// the image in one table, and DS C holds one table per row of the image. The
// key is the sum R+G+B of the pixel, as the assignment demands.
//
// The sum can only be a value from 0 to 765, so the number of different keys is
// known in advance. The number of buckets is given to the constructor, because
// the two uses need different sizes: the table of the whole image can afford one
// bucket per possible sum, a table that holds a single row cannot.
//
// Collisions are solved by chaining: every bucket is a chain of nodes. Two kinds
// of collision happen here. Pixels with the same sum always land in the same
// chain, and there are many of them in a photograph. Pixels with a different sum
// land in the same chain when the two sums give the same bucket, which is why
// every search compares the real sum again and does not trust the bucket alone.
//
// Every chain keeps a pointer to its last node, so a pixel is appended in
// constant time and the chain stays in the order the pixels were inserted. That
// order matters: the search of the menu has to report the first pixel of the
// structure, not an arbitrary one.
//
// The table stores pointers to pixels, it owns only its nodes, and it performs
// no input and no output. Core does that.
class HashTableDS
{
    int bucketCount;       // number of chains, chosen by the caller
    HashNode** firstNode;  // array with the first node of every chain
    HashNode** lastNode;   // array with the last node, so insert stays O(1)
    long long storedPixels;

    int bucketOf(int p_sum);   // the hash function itself

public:
    HashTableDS(int p_bucketCount);
    ~HashTableDS();

    void insert(RGBPixelXY* p_pixel);        // appends at the end of its chain
    RGBPixelXY* findFirst(int p_sum);        // first pixel with that sum, nullptr if none
    HashNode* getChain(int p_sum);           // first node of the chain, to walk all of them

    int sumOfPixel(RGBPixelXY* p_pixel);     // R+G+B, the key of this table

    int getBucketCount();
    long long getStoredPixels();
    int getUsedBuckets();                    // chains that hold at least one pixel
    int getLongestChain();                   // nodes in the longest chain
};

#endif // HASHTABLEDS_HPP
