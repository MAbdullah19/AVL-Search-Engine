// heap.cpp
// Min-heap stored in two parallel arrays.
// For the element at index i: parent = (i-1)/2, left = 2i+1, right = 2i+2.

#include "heap.h"

int heapIDs[K + 1];        // +1 slot: we briefly hold K+1 items before removing the min
double heapScores[K + 1];
int heapSize = 0;

// swaps two heap entries
void swapEntries(int i, int j) {
    int tempID = heapIDs[i];
    heapIDs[i] = heapIDs[j];
    heapIDs[j] = tempID;

    double tempScore = heapScores[i];
    heapScores[i] = heapScores[j];
    heapScores[j] = tempScore;
}

// moves an entry up while it is smaller than its parent
void siftUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heapScores[i] < heapScores[parent]) {
            swapEntries(i, parent);
            i = parent;
        } else {
            break;
        }
    }
}

// moves an entry down while it is bigger than one of its children
void siftDown(int i) {
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < heapSize && heapScores[left] < heapScores[smallest]) smallest = left;
        if (right < heapSize && heapScores[right] < heapScores[smallest]) smallest = right;

        if (smallest == i) break;   // heap property holds
        swapEntries(i, smallest);
        i = smallest;
    }
}

// removes the root (smallest score): move last item to root, then sift down
void removeMin() {
    heapSize--;
    heapIDs[0] = heapIDs[heapSize];
    heapScores[0] = heapScores[heapSize];
    siftDown(0);
}

// keeps size <= K
void heapPush(int docID, double score) {
    heapIDs[heapSize] = docID;
    heapScores[heapSize] = score;
    heapSize++;
    siftUp(heapSize - 1);

    if (heapSize > K) removeMin();   // too many: throw away the worst one
}

// best first (empties the heap)
vector<pair<int,double> > getTopK() {
    vector<pair<int,double> > result;

    // extracting the minimum repeatedly gives worst -> best
    while (heapSize > 0) {
        result.push_back(make_pair(heapIDs[0], heapScores[0]));
        removeMin();
    }

    // reverse by hand so the best result comes first
    int n = result.size();
    for (int i = 0; i < n / 2; i++) {
        pair<int,double> temp = result[i];
        result[i] = result[n - 1 - i];
        result[n - 1 - i] = temp;
    }
    return result;
}

// resets the heap before a new query
void heapClear() {
    heapSize = 0;
}
