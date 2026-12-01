// heap.h
// Array-based MIN-heap that keeps only the best K (= 5) results.
// Why a min-heap? The root is always the WORST of the current top K, so a new
// score only has to beat the root. Each push is O(log K), giving O(M log K)
// for M documents instead of O(M log M) for sorting all of them.

#ifndef HEAP_H
#define HEAP_H

#include <vector>
#include <utility>
using namespace std;

const int K = 5;   // how many results we keep

void heapPush(int docID, double score);   // keeps size <= K
vector<pair<int,double> > getTopK();      // best first (empties the heap)
void heapClear();                         // resets the heap before a new query

#endif
