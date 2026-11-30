// Tariq Shallow
// November 30, 2026

#include <iostream>
#include <ctime>
#include <cstdlib>

#include "Heap.h"

using namespace std;

int main()
{
    srand(time(0));

    aal::Heap<int> maxHeap(true);
    aal::Heap<int> minHeap(false);

    // Insert 30 random values into each heap
    for (int i = 0; i < 30; i++)
    {
        int value1 = rand() % 100;
        int value2 = rand() % 100;

        maxHeap.insert(value1);
        minHeap.insert(value2);
    }

    // Check heap properties
    if (!aal::isMaxHeap(maxHeap))
    {
        cout << "Error: max-heap property violated." << endl;
        return 1;
    }

    if (!aal::isMinHeap(minHeap))
    {
        cout << "Error: min-heap property violated." << endl;
        return 1;
    }

    cout << "Max Heap:" << endl;
    cout << maxHeap.toString() << endl;

    cout << endl;

    cout << "Min Heap:" << endl;
    cout << minHeap.toString() << endl;

    cout << endl;

    for (int i = 0; i < 5; i++)
    {
        size_t maxIndex = rand() % maxHeap.size();
        size_t minIndex = rand() % minHeap.size();

        maxHeap.remove(maxIndex);
        minHeap.remove(minIndex);
    }

    // Check heap properties again
    if (!aal::isMaxHeap(maxHeap))
    {
        cout << "Error: max-heap property violated after removal." << endl;
        return 1;
    }

    if (!aal::isMinHeap(minHeap))
    {
        cout << "Error: min-heap property violated after removal." << endl;
        return 1;
    }

    cout << "Max Heap after removals:" << endl;
    cout << maxHeap.toString() << endl;

    cout << endl;

    cout << "Min Heap after removals:" << endl;
    cout << minHeap.toString() << endl;

    return 0;
}