#include "Core.hpp"

// Nothing is loaded when the object is created.
Core::Core()
{
    fileName = "";
    width = 0;
    height = 0;
    image = nullptr;
    pixelsInA = 0;
    pixelsInC = 0;
    hashTableD = nullptr;
    pixelsInD = 0;
    baselineNanos = 0;
    buildTimeA = 0;
    buildTimeB = 0;
    buildTimeC = 0;
    buildTimeD = 0;
}

// This destructor is the "clean all allocated memory" of menu option 4. The
// pixels are released here, each one exactly once, and after them the library
// object. The structures free their own nodes in their own destructors.
Core::~Core()
{
    releasePixels();

    if (hashTableD != nullptr)
    {
        delete hashTableD;    // deletes the chains of the table, not the pixels
        hashTableD = nullptr;
    }

    if (image != nullptr)
    {
        delete image;    // the library destructor frees the image block itself
        image = nullptr;
    }

    std::cout << "All allocated memory released." << std::endl;
}

void Core::run()
{
    std::cout << "=== DATA STRUCTURES - LAB ASSIGNMENT 2 ===" << std::endl;
    std::cout << "Linear and non-linear data structures over the pixels of a BMP image."
              << std::endl;

    if (askImageAndLoad())
    {
        showImageInfo();
        scanPixels();

        buildStackA();                   // DS A, stack, one node per pixel
        buildListOfListsB();             // DS B, one list per row
        buildListOfTablesC();            // DS C, one hash table per row
        buildTableD();                   // DS D, one hash table for the whole image
        showBuildTimes();                // the four times next to each other
        // All four keep pointers to the same pixel objects, which Core owns.

        showMenu();
    }
    else
    {
        std::cout << std::endl << "No image was loaded, there is nothing to do." << std::endl;
    }
}

// Asks for a file name until an image is loaded, or until the user types q.
// The library reports what went wrong, so a wrong name is not fatal.
bool Core::askImageAndLoad()
{
    bool loaded = false;
    bool quit = false;

    while (!loaded && !quit)
    {
        std::cout << std::endl << "Name of the BMP image (q to quit): ";
        std::cin >> fileName;

        if (std::cin.eof() || fileName == "q")
        {
            quit = true;
        }
        else if (!hasBmpExtension(fileName))
        {
            std::cout << "  Only BMP images are accepted: the name must end in .bmp"
                      << std::endl;
        }
        else
        {
            image = new TinyImageJM(fileName);

            if (image->loadImageFromDisk())
            {
                width = image->getWidth();
                height = image->getHeight();
                loaded = true;
            }
            else
            {
                std::cout << "  Could not load it: " << image->getInternalError() << std::endl;
                delete image;      // ask again with a fresh object
                image = nullptr;
            }
        }
    }

    return loaded;
}

// True when the name ends in .bmp, in capitals or not. The library checks the
// two "BM" bytes as well, this only rejects obvious mistakes early.
bool Core::hasBmpExtension(std::string p_name)
{
    bool result = false;
    std::string ending = ".bmp";

    if (p_name.length() > ending.length())
    {
        std::string tail = p_name.substr(p_name.length() - ending.length());

        for (unsigned int i = 0; i < tail.length(); i++)
        {
            tail[i] = (char)std::tolower(tail[i]);
        }

        result = (tail == ending);
    }

    return result;
}

void Core::showImageInfo()
{
    std::cout << std::endl << "--- STAGE 1: image loaded ---" << std::endl;
    std::cout << "  file:    " << fileName << std::endl;
    std::cout << "  size:    " << width << " x " << height << " pixels" << std::endl;
    std::cout << "  pixels:  " << (long long)width * (long long)height << std::endl;
    std::cout << "  padding: " << (width % 4) << " byte(s) per row, skipped by the library"
              << std::endl;
}

// Baseline measurement of sprint 1: read every pixel once, without storing it
// anywhere. It proves that the library, the loop order (row by row) and the
// timer work, and it gives us the pure reading cost to compare the cost of
// filling A, B, C and D against. One single pixel object is reused on purpose,
// so this measurement allocates nothing.
// The sum R+G+B printed here is the key the hash tables of C and D will use, so
// its range (0 to 765) is worth seeing for the real images.
void Core::scanPixels()
{
    Chrono chrono;
    RGBPixelXY pixel;        // reused; its own x and y stay 0, only the colour is read
    long long pixelCount = 0;
    long long sumOfSums = 0;
    int sumMin = 765;
    int sumMax = 0;

    std::cout << std::endl << "--- baseline: reading every pixel once, no DS yet ---"
              << std::endl;

    chrono.start();

    for (int y = 0; y < height; y++)          // row by row, as stage 1 demands
    {
        for (int x = 0; x < width; x++)       // and every pixel of the row
        {
            if (pixel.getFromRaw(image->getImagePointertoInternal(), width, height, x, y))
            {
                int sum = (int)pixel.getR() + (int)pixel.getG() + (int)pixel.getB();

                sumOfSums = sumOfSums + sum;

                if (sum < sumMin)
                {
                    sumMin = sum;
                }

                if (sum > sumMax)
                {
                    sumMax = sum;
                }

                pixelCount++;
            }
        }
    }

    long long nanos = chrono.elapsedNanos();
    baselineNanos = nanos;

    std::cout << "  pixels read:   " << pixelCount << std::endl;
    std::cout << "  time:          " << nanos << " ns" << std::endl;

    if (pixelCount > 0)
    {
        std::cout << "  per pixel:     " << (nanos / pixelCount) << " ns" << std::endl;
        std::cout << "  R+G+B:         min " << sumMin << ", max " << sumMax
                  << ", average " << (sumOfSums / pixelCount) << std::endl;
    }
}

// DS A: one pixel object per point of the image, pushed in reading order, row
// by row. The pixel objects are created here because Core owns them: A, B, C and
// D will all point to these same objects instead of copying them, which keeps
// four structures over the same image affordable.
// The measured time is the cost of 640000 allocations plus 640000 pushes; the
// baseline above is the same walk without storing anything, so the difference is
// the price of the data structure itself.
void Core::buildStackA()
{
    Chrono chrono;

    std::cout << std::endl << "--- DS A: stack with every pixel ---" << std::endl;

    chrono.start();

    for (int y = 0; y < height; y++)          // row by row, as stage 1 demands
    {
        for (int x = 0; x < width; x++)       // and every pixel of the row
        {
            RGBPixelXY* pixel = new RGBPixelXY(x, y);

            pixel->getFromRaw(image->getImagePointertoInternal(), width, height, x, y);
            stackA.push(pixel);
            pixelsInA++;
        }
    }

    long long nanos = chrono.elapsedNanos();
    buildTimeA = nanos;
    RGBPixelXY* topPixel = stackA.top();

    std::cout << "  pixels pushed: " << pixelsInA << std::endl;
    std::cout << "  time:          " << nanos << " ns" << std::endl;

    if (pixelsInA > 0)
    {
        std::cout << "  per pixel:     " << (nanos / pixelsInA) << " ns" << std::endl;
    }

    if (topPixel != nullptr)
    {
        std::cout << "  top of stack:  (" << topPixel->getX() << ", " << topPixel->getY()
                  << ")  R " << (int)topPixel->getR()
                  << "  G " << (int)topPixel->getG()
                  << "  B " << (int)topPixel->getB()
                  << "   (the pixel pushed last)" << std::endl;
    }
}

// DS B: a list of lists, one row of the image per row of the outer list.
//
// B is filled from A and creates no new pixel objects, because every structure
// of stage 1 has to hold the same pixels. A stack can only be read from its
// top, so the pixels are first moved to a temporary stack, which turns the
// order around and puts the first pixel of the image on top. Reading that
// temporary stack then gives the pixels in reading order: every pixel goes into
// its row of B and at the same time back onto A, so A is exactly as it was
// before. That is 2*N pops and 2*N pushes, so still O(N), and not one byte of
// extra pixel memory.
//
// A new row starts whenever the y coordinate changes, which is why the rows of
// B end up in the same order as the rows of the image.
void Core::buildListOfListsB()
{
    Chrono chrono;
    StackDS helper;        // temporary, to read A without losing it
    RowList* currentRow = nullptr;
    long long pixelsInB = 0;
    long long restored = 0;
    int lastY = -1;

    std::cout << std::endl << "--- DS B: list of lists (rows and pixels) ---" << std::endl;

    chrono.start();

    while (!stackA.isEmpty())
    {
        helper.push(stackA.pop());
    }

    while (!helper.isEmpty())
    {
        RGBPixelXY* pixel = helper.pop();

        if ((int)pixel->getY() != lastY)
        {
            currentRow = new RowList();      // the image list owns this row
            imageListB.addRow(currentRow);
            lastY = (int)pixel->getY();
        }

        currentRow->insertEnd(pixel);
        pixelsInB++;

        stackA.push(pixel);                  // put A back together
        restored++;
    }

    long long nanos = chrono.elapsedNanos();
    buildTimeB = nanos;
    RowList* firstRow = imageListB.getFirstRow();

    std::cout << "  rows:          " << imageListB.getNumRows() << std::endl;
    std::cout << "  pixels:        " << pixelsInB << std::endl;

    if (firstRow != nullptr)
    {
        ListNode* firstNode = firstRow->getFirstNode();

        std::cout << "  first row:     " << firstRow->getSize() << " pixels" << std::endl;

        // proof that the rows and the pixels inside them are in reading order
        if (firstNode != nullptr)
        {
            RGBPixelXY* firstPixel = firstNode->getPixel();

            std::cout << "  first pixel:   (" << firstPixel->getX() << ", "
                      << firstPixel->getY() << ")  R " << (int)firstPixel->getR()
                      << "  G " << (int)firstPixel->getG()
                      << "  B " << (int)firstPixel->getB() << std::endl;
        }
    }

    std::cout << "  time:          " << nanos << " ns" << std::endl;

    if (pixelsInB > 0)
    {
        std::cout << "  per pixel:     " << (nanos / pixelsInB) << " ns" << std::endl;
    }

    std::cout << "  stack A:       " << restored << " pixels pushed back, A is unchanged"
              << std::endl;
}

// DS C: a list of hash tables, one table per row of the image.
//
// The same ADT as DS D, used a second time with a different size. A row holds
// as many pixels as the image is wide, a few hundred to a few thousand, so a
// table of 769 buckets per row would be almost empty and the list would carry
// hundreds of thousands of unused pointers. 127 is a prime number well below
// the 766 possible sums: the array per row stays small and the chains stay
// short. Different sums do share a bucket at this size, which is why every
// search compares the real sum again, exactly as in DS D.
//
// C is filled from B and creates no new pixel objects. Walking B row by row
// also gives every table its pixels in the order of the image.
void Core::buildListOfTablesC()
{
    Chrono chrono;
    const int bucketsPerRow = 127;
    int longestChain = 0;

    std::cout << std::endl << "--- DS C: one hash table per row ---" << std::endl;

    chrono.start();

    for (RowList* row = imageListB.getFirstRow(); row != nullptr; row = row->getNextRow())
    {
        HashTableDS* table = tableListC.addRow(bucketsPerRow);

        for (ListNode* node = row->getFirstNode(); node != nullptr; node = node->getNext())
        {
            table->insert(node->getPixel());
            pixelsInC++;
        }
    }

    long long nanos = chrono.elapsedNanos();
    buildTimeC = nanos;

    // The worst case of a search in C is the longest chain of any of its rows.
    for (TableNode* row = tableListC.getFirstRow(); row != nullptr; row = row->getNext())
    {
        int chain = row->getTable()->getLongestChain();

        if (chain > longestChain)
        {
            longestChain = chain;
        }
    }

    std::cout << "  rows:          " << tableListC.getRowCount() << std::endl;
    std::cout << "  pixels stored: " << pixelsInC << std::endl;
    std::cout << "  time:          " << nanos << " ns" << std::endl;

    if (pixelsInC > 0)
    {
        std::cout << "  per pixel:     " << (nanos / pixelsInC) << " ns" << std::endl;
    }

    std::cout << "  buckets:       " << bucketsPerRow << " per row" << std::endl;
    std::cout << "  longest chain: " << longestChain
              << " pixels (worst case of a search in one row)" << std::endl;
}

// DS D: one hash table holding every pixel of the image, with the sum R+G+B as
// the key.
//
// The size is 769 buckets. The sum of three bytes is a value from 0 to 765, so
// 766 different keys exist, and 769 is the first prime number above that. With
// a table that large the remainder of the division is the key itself, so two
// different sums never share a bucket and a search only ever walks pixels that
// really have the sum that was asked for. The price is one array of 769 entries,
// which is nothing next to the pixels themselves.
//
// D is filled from B and creates no new pixel objects: the list of lists can be
// walked in reading order without changing it, so the table ends up holding the
// pixels of every row in the order they appear in the image.
void Core::buildTableD()
{
    Chrono chrono;
    const int bucketCount = 769;

    std::cout << std::endl << "--- DS D: hash table over the whole image ---" << std::endl;

    chrono.start();
    hashTableD = new HashTableDS(bucketCount);

    for (RowList* row = imageListB.getFirstRow(); row != nullptr; row = row->getNextRow())
    {
        for (ListNode* node = row->getFirstNode(); node != nullptr; node = node->getNext())
        {
            hashTableD->insert(node->getPixel());
            pixelsInD++;
        }
    }

    long long nanos = chrono.elapsedNanos();
    buildTimeD = nanos;

    std::cout << "  pixels stored: " << pixelsInD << std::endl;
    std::cout << "  time:          " << nanos << " ns" << std::endl;

    if (pixelsInD > 0)
    {
        std::cout << "  per pixel:     " << (nanos / pixelsInD) << " ns" << std::endl;
    }

    // These two numbers justify the size of the table in the documentation: how
    // many of the 766 possible sums the image really uses, and how many pixels
    // a search has to walk in the worst case.
    std::cout << "  buckets used:  " << hashTableD->getUsedBuckets()
              << " of " << hashTableD->getBucketCount() << std::endl;
    std::cout << "  longest chain: " << hashTableD->getLongestChain()
              << " pixels (worst case of a search)" << std::endl;
}

// The four build times of stage 1 next to each other. The assignment asks for
// the time of the creation of every structure, and only side by side do the
// numbers say anything: the baseline is the same walk over the pixels without
// storing them, so the difference between it and a structure is what that
// structure costs on top of simply reading the image.
//
// A also pays for creating the pixel objects, which is why it looks expensive
// although a push is the cheapest operation here. B pays for a node per pixel
// and for moving the pixels through a temporary stack. C and D only add one
// node per pixel to a chain, so they are the cheapest of the four.
void Core::showBuildTimes()
{
    std::cout << std::endl << "--- stage 1 finished: time to build each structure ---"
              << std::endl;
    std::cout << "  pixels: " << pixelsInA << std::endl;
    std::cout << "  " << std::setw(4) << "DS" << std::setw(24) << "what it is"
              << std::setw(16) << "total (ns)" << std::setw(12) << "ns/pixel" << std::endl;

    printTimeRow("-", "reading only, no DS", baselineNanos);
    printTimeRow("A", "stack", buildTimeA);
    printTimeRow("B", "list of lists", buildTimeB);
    printTimeRow("C", "list of hash tables", buildTimeC);
    printTimeRow("D", "hash table", buildTimeD);
}

// One line of that table. Kept apart so the table itself stays readable.
void Core::printTimeRow(std::string p_name, std::string p_what, long long p_nanos)
{
    long long perPixel = 0;

    if (pixelsInA > 0)
    {
        perPixel = p_nanos / pixelsInA;
    }

    std::cout << "  " << std::setw(4) << p_name << std::setw(24) << p_what
              << std::setw(16) << p_nanos << std::setw(12) << perPixel << std::endl;
}

// The pixel objects are shared by all the data structures, so exactly one place
// may delete them, otherwise the same address would be freed more than once.
// That place is the stack A: it holds every pixel exactly once and no operation
// of the program ever empties it. B, C, D and the tree T only delete their own
// nodes.
void Core::releasePixels()
{
    long long released = 0;

    while (!stackA.isEmpty())
    {
        RGBPixelXY* pixel = stackA.pop();

        delete pixel;
        released++;
    }

    if (released > 0)
    {
        std::cout << "  pixels released: " << released << std::endl;
    }
}

// The menu of stage 2. It repeats until the user chooses Exit. A menu loop is
// not relevant for the efficiency study (addendum A): it processes one option at
// a time and the program waits for the user, not the other way round.
void Core::showMenu()
{
    int option = 0;

    do
    {
        std::cout << std::endl << "--- STAGE 2: menu ---" << std::endl;
        std::cout << "  1. Search the first pixel with a given R+G+B in A, B, C and D"
                  << std::endl;
        std::cout << "  2. Search in C and build the ordered binary tree T" << std::endl;
        std::cout << "  3. Export image quadrants as BMP files" << std::endl;
        std::cout << "  4. Exit" << std::endl;

        option = askNumber("  Option: ", 1, 4);

        if (option == 1)
        {
            searchInAllStructures();
        }
        else if (option == 2)
        {
            searchInListOfTables();
        }
        else if (option == 3)
        {
            otherOperation();
        }
    }
    while (option != 4);

    std::cout << std::endl << "Exit chosen." << std::endl;
}

// Menu option 1. The user gives three colour components, and the program looks
// for the first pixel whose sum R+G+B is the same, once in every structure, and
// reports what each one found and how long it took.
//
// The sum is the criterion, not the three components on their own: the lecturer
// confirmed that reading on 30 November. (10, 20, 30) and (30, 20, 10) are
// therefore both answers for the sum 60.
//
// The four structures do not have to find the same pixel, and that is the point
// of the comparison. A is searched from its top, which is the end of the image,
// while B, C and D are searched in reading order. The times differ even more
// than the results: B walks the pixels one by one, C only the chain of that sum
// in every row, and D a single chain.
void Core::searchInAllStructures()
{
    int red = askNumber("  R (0-255): ", 0, 255);
    int green = askNumber("  G (0-255): ", 0, 255);
    int blue = askNumber("  B (0-255): ", 0, 255);
    int target = red + green + blue;
    Chrono chrono;
    RGBPixelXY* found = nullptr;
    long long nanos = 0;

    std::cout << std::endl << "--- search for the first pixel with R+G+B = " << target
              << " ---" << std::endl;
    std::cout << "  " << std::setw(4) << "DS" << std::setw(26) << "first pixel found"
              << std::setw(16) << "time (ns)" << std::endl;

    chrono.start();
    found = stackA.findFirst(target);
    nanos = chrono.elapsedNanos();
    printSearchResult("A", found, nanos);

    chrono.start();
    found = findFirstInB(target);
    nanos = chrono.elapsedNanos();
    printSearchResult("B", found, nanos);

    chrono.start();
    found = tableListC.findFirst(target);
    nanos = chrono.elapsedNanos();
    printSearchResult("C", found, nanos);

    chrono.start();
    found = hashTableD->findFirst(target);
    nanos = chrono.elapsedNanos();
    printSearchResult("D", found, nanos);
}

// DS B is a plain list of lists, so it has no search of its own: walking it is
// the job of whoever needs the pixels, and here that is Core. Row by row and
// inside a row pixel by pixel, which is the reading order of the image.
RGBPixelXY* Core::findFirstInB(int p_sum)
{
    RGBPixelXY* result = nullptr;
    RowList* row = imageListB.getFirstRow();

    while (row != nullptr && result == nullptr)
    {
        ListNode* node = row->getFirstNode();

        while (node != nullptr && result == nullptr)
        {
            RGBPixelXY* pixel = node->getPixel();
            int sum = (int)pixel->getR() + (int)pixel->getG() + (int)pixel->getB();

            if (sum == p_sum)
            {
                result = pixel;
            }
            else
            {
                node = node->getNext();
            }
        }

        row = row->getNextRow();
    }

    return result;
}

// One line of the result table of menu option 1. The text of the pixel is built
// first and then printed in one column, so that the table stays aligned whether
// a pixel was found or not.
void Core::printSearchResult(std::string p_name, RGBPixelXY* p_pixel, long long p_nanos)
{
    std::string text = "not found";

    if (p_pixel != nullptr)
    {
        text = "(" + std::to_string(p_pixel->getX()) + ", "
             + std::to_string(p_pixel->getY()) + ") RGB "
             + std::to_string((int)p_pixel->getR()) + "/"
             + std::to_string((int)p_pixel->getG()) + "/"
             + std::to_string((int)p_pixel->getB());
    }

    std::cout << "  " << std::setw(4) << p_name << std::setw(26) << text
              << std::setw(16) << p_nanos << std::endl;
}

// Walk C in row order and time only the insertions into T.
long long Core::buildTreeFromC(int p_sum)
{
    Chrono timer;
    long long totalInsertNanos = 0;

    for (TableNode* row = tableListC.getFirstRow(); row != nullptr; row = row->getNext())
    {
        HashTableDS* table = row->getTable();

        // A chain can contain pixels with several different sums.
        for (HashNode* node = table->getChain(p_sum); node != nullptr; node = node->getNext())
        {
            RGBPixelXY* pixel = node->getPixel();

            if (table->sumOfPixel(pixel) == p_sum)
            {
                timer.start();
                treeT.insert(pixel);
                totalInsertNanos += timer.elapsedNanos();
            }
        }
    }

    return totalInsertNanos;
}

void Core::printTreeNode(TreeNode* p_node)
{
    if (p_node == nullptr)
    {
        std::cout << "-";
    }
    else
    {
        RGBPixelXY* pixel = p_node->getPixel();
        std::cout << '(' << pixel->getX() << ',' << pixel->getY() << ')';
    }
}

// Print child links so the tree structure is visible without recursion.
//
// Only the first nodes are listed. A frequent sum fills the tree with hundreds
// of thousands of pixels, and one line each would bury every other number of the
// program in the terminal. The assignment asks for output that shows the
// behaviour and stays readable, so the shape is shown by the root, the height
// and the first nodes in order, and the rest is counted.
void Core::printTree()
{
    const long long maxLines = 20;
    long long printed = 0;

    std::cout << "  Tree root: ";
    printTreeNode(treeT.getRoot());
    std::cout << "  |  Height: " << treeT.getHeight() << '\n';

    for (TreeNode* node = treeT.getFirstInOrder(); node != nullptr && printed < maxLines;
         node = treeT.getNextInOrder(node))
    {
        std::cout << "  ";
        printTreeNode(node);
        std::cout << " -> L: ";
        printTreeNode(node->getLeft());
        std::cout << ", R: ";
        printTreeNode(node->getRight());
        std::cout << '\n';
        printed++;
    }

    if (treeT.getSize() > maxLines)
    {
        std::cout << "  ... and " << (treeT.getSize() - maxLines)
                  << " more nodes, walked in order of x and then y\n";
    }
}

void Core::searchInListOfTables()
{
    const int red = askNumber("  R (0-255): ", 0, 255);
    const int green = askNumber("  G (0-255): ", 0, 255);
    const int blue = askNumber("  B (0-255): ", 0, 255);

    if (!std::cin.eof())
    {
        treeT.clear();
        const long long totalNanos = buildTreeFromC(red + green + blue);
        const long long count = treeT.getSize();

        std::cout << "  Tree pixels: " << count << '\n';
        std::cout << "  Total insertion time: " << totalNanos << " ns\n";

        if (count > 0)
        {
            const double averageNanos = static_cast<double>(totalNanos) / count;
            std::cout << "  Average per insertion: " << averageNanos << " ns\n";
        }
        else
        {
            std::cout << "  Average per insertion: n/a\n";
        }

        printTree();
    }
}

// Menu option 3, the operation assigned to this group. The time of the data
// structure itself is measured like the time of A, B, C and D: building the two
// levels of the quad tree and copying every pixel of DS B into its leaf. Writing
// the sixteen files is file access and not work of the structure, so it is
// measured apart and the two numbers are not added up.
void Core::otherOperation()
{
    QuadTreeDS tree;
    Chrono chrono;

    if (!tree.build(width, height))
    {
        std::cout << (width < 2 || height < 2
                      ? "Image is too small to split into four quadrants.\n"
                      : "Image is too small for two levels of subdivision.\n");
    }
    else if (prepareLeafImages(tree) && copyPixelsToLeaves(tree))
    {
        long long buildNanos = chrono.elapsedNanos();

        chrono.start();
        saveLeafImages(tree);

        std::cout << "  quad tree and pixel copy: " << buildNanos << " ns" << std::endl;
        std::cout << "  writing the 16 files:     " << chrono.elapsedNanos() << " ns"
                  << std::endl;
    }
}

bool Core::prepareLeafImages(const QuadTreeDS& p_tree)
{
    bool ready = true;
    QuadNode* root = p_tree.getRoot();

    for (int i = 0; i < 16 && ready; i++)
    {
        QuadNode* leaf = root->getChild(i / 4)->getChild(i % 4);
        ready = leaf->allocatePixels();

        if (ready)
        {
            std::cout << "  Leaf at (" << leaf->getX() << ", " << leaf->getY()
                      << "): " << leaf->getWidth() << " x " << leaf->getHeight() << '\n';
        }
    }

    if (!ready)
    {
        std::cout << "Could not allocate memory for a leaf image.\n";
    }

    return ready;
}

bool Core::copyPixelsToLeaves(const QuadTreeDS& p_tree)
{
    bool copied = true;
    std::size_t copiedPixels = 0;

    // B supplies the existing pixels in reading order.
    for (RowList* row = imageListB.getFirstRow(); row != nullptr && copied;
         row = row->getNextRow())
    {
        for (ListNode* node = row->getFirstNode(); node != nullptr && copied;
             node = node->getNext())
        {
            RGBPixelXY* pixel = node->getPixel();
            const unsigned int x = pixel->getX();
            const unsigned int y = pixel->getY();
            QuadNode* leaf = p_tree.getLeaf(x, y);

            // Convert image coordinates into coordinates relative to the leaf.
            copied = leaf != nullptr &&
                     pixel->setIntoRaw(leaf->getPixels(), leaf->getWidth(), leaf->getHeight(),
                                       x - leaf->getX(), y - leaf->getY());
            if (copied)
            {
                copiedPixels++;
            }
        }
    }

    if (copied)
    {
        std::cout << "Pixels copied to leaves: " << copiedPixels
                  << " / " << static_cast<std::size_t>(width) * height << '\n';
    }
    else
    {
        std::cout << "Could not copy a pixel into its leaf image.\n";
    }

    return copied;
}

void Core::saveLeafImages(const QuadTreeDS& p_tree)
{
    const std::string prefix = fileName.substr(0, fileName.size() - 4) + "_leaf_";
    QuadNode* root = p_tree.getRoot();
    int savedLeaves = 0;

    for (int i = 0; i < 16; i++)
    {
        QuadNode* leaf = root->getChild(i / 4)->getChild(i % 4);
        const std::string outputName = prefix + std::to_string(leaf->getX())
                                     + "_" + std::to_string(leaf->getY()) + ".bmp";
        TinyImageJM outputImage(outputName);

        // The library refuses to write a file that is already there, so a second
        // run of this option would save nothing at all. The file of an earlier
        // run is removed first, which makes the option repeatable.
        std::remove(outputName.c_str());

        // TinyImageJM takes ownership and frees the buffer.
        outputImage.setNewImagePointerWithOldRemoval(
            leaf->releasePixels(), leaf->getWidth(), leaf->getHeight());

        const int result = outputImage.saveImageToDisk(outputName);

        if (result == 0)
        {
            savedLeaves++;
        }
        else
        {
            std::cout << "  " << outputName << " could not be saved.\n";
        }
    }

    std::cout << "  Saved BMP files: " << savedLeaves << " / 16"
              << " (a file of an earlier run is replaced)\n";
}


// Asks for a number and does not give up until it is inside the range. Letters
// are cleared from cin, end of input counts as the last option, which is Exit.
int Core::askNumber(std::string p_text, int p_min, int p_max)
{
    int number = p_min - 1;

    while (number < p_min || number > p_max)
    {
        std::cout << p_text;
        std::cin >> number;

        if (std::cin.eof())
        {
            number = p_max;
        }
        else if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            number = p_min - 1;
        }

        if (number < p_min || number > p_max)
        {
            std::cout << "  Please type a number from " << p_min << " to " << p_max
                      << std::endl;
        }
    }

    return number;
}
