#include "HashTableDS.hpp"

// The two arrays hold one entry per chain. They are the only arrays of the
// program: a hash table is defined by a fixed number of buckets, and the part
// that grows with the data, the chains, is built with nodes and pointers.
HashTableDS::HashTableDS(int p_bucketCount)
{
    bucketCount = p_bucketCount;

    if (bucketCount < 1)
    {
        bucketCount = 1;
    }

    firstNode = new HashNode*[bucketCount];
    lastNode = new HashNode*[bucketCount];
    storedPixels = 0;

    for (int i = 0; i < bucketCount; i++)
    {
        firstNode[i] = nullptr;
        lastNode[i] = nullptr;
    }
}

// Deletes the nodes of every chain and the two arrays, never a pixel.
HashTableDS::~HashTableDS()
{
    for (int i = 0; i < bucketCount; i++)
    {
        HashNode* walker = firstNode[i];

        while (walker != nullptr)
        {
            HashNode* oldNode = walker;

            walker = walker->getNext();
            delete oldNode;
        }
    }

    delete[] firstNode;
    delete[] lastNode;
}

// The hash function. The key is already a small number, so the remainder of the
// division by the number of buckets spreads the keys evenly over the table.
int HashTableDS::bucketOf(int p_sum)
{
    return p_sum % bucketCount;
}

int HashTableDS::sumOfPixel(RGBPixelXY* p_pixel)
{
    return (int)p_pixel->getR() + (int)p_pixel->getG() + (int)p_pixel->getB();
}

// Appends the pixel at the end of its chain, which keeps the insertion order.
void HashTableDS::insert(RGBPixelXY* p_pixel)
{
    if (p_pixel != nullptr)
    {
        int bucket = bucketOf(sumOfPixel(p_pixel));
        HashNode* newNode = new HashNode(p_pixel);

        if (firstNode[bucket] == nullptr)
        {
            firstNode[bucket] = newNode;
        }
        else
        {
            lastNode[bucket]->setNext(newNode);
        }

        lastNode[bucket] = newNode;
        storedPixels++;
    }
}

// Walks one chain and returns the first pixel whose real sum is the one asked
// for. The chain may also hold pixels of other sums, because two sums can share
// a bucket, so the sum is compared again for every node.
RGBPixelXY* HashTableDS::findFirst(int p_sum)
{
    RGBPixelXY* result = nullptr;

    if (p_sum >= 0 && p_sum <= 765)
    {
        HashNode* walker = firstNode[bucketOf(p_sum)];

        while (walker != nullptr && result == nullptr)
        {
            if (sumOfPixel(walker->getPixel()) == p_sum)
            {
                result = walker->getPixel();
            }
            else
            {
                walker = walker->getNext();
            }
        }
    }

    return result;
}

// The first node of the chain of that sum. The caller walks it with getNext()
// and checks the sum of every pixel itself, which is what menu option 2 needs
// to collect all the pixels of one sum.
HashNode* HashTableDS::getChain(int p_sum)
{
    HashNode* result = nullptr;

    if (p_sum >= 0 && p_sum <= 765)
    {
        result = firstNode[bucketOf(p_sum)];
    }

    return result;
}

int HashTableDS::getBucketCount()
{
    return bucketCount;
}

long long HashTableDS::getStoredPixels()
{
    return storedPixels;
}

// How many chains are not empty. Together with the longest chain this says how
// well the table is filled, which is the justification of its size in the
// documentation.
int HashTableDS::getUsedBuckets()
{
    int used = 0;

    for (int i = 0; i < bucketCount; i++)
    {
        if (firstNode[i] != nullptr)
        {
            used++;
        }
    }

    return used;
}

// The length of the longest chain is the worst case of a search in this table.
int HashTableDS::getLongestChain()
{
    int longest = 0;

    for (int i = 0; i < bucketCount; i++)
    {
        int length = 0;

        for (HashNode* walker = firstNode[i]; walker != nullptr; walker = walker->getNext())
        {
            length++;
        }

        if (length > longest)
        {
            longest = length;
        }
    }

    return longest;
}
