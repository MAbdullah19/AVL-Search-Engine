// ranker.h
// Scores every document against a query using TF-IDF.
// Scores live in a plain array indexed by docID: docIDs are 0..N-1, so
// adding to a document's score is a direct O(1) array access.

#ifndef RANKER_H
#define RANKER_H

#include <string>
#include <vector>
using namespace std;

vector<double> scoreQuery(vector<string> queryTerms, int totalDocs);  // TF-IDF per docID

#endif
