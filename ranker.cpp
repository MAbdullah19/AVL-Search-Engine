// ranker.cpp
// TF-IDF scoring.
//   tf  = how many times the term appears in the document (freq)
//   idf = log(N / df)  -> rare words get a high weight, common words a low one
//   score(doc) = sum over query terms of tf * idf

#include "ranker.h"
#include "index.h"
#include <cmath>

// TF-IDF per docID
vector<double> scoreQuery(vector<string> queryTerms, int totalDocs) {
    vector<double> scores(totalDocs, 0.0);   // scores[docID], all start at 0

    for (int i = 0; i < (int)queryTerms.size(); i++) {
        int df = docFrequency(queryTerms[i]);
        if (df == 0) continue;               // term not in any document: skip

        double idf = log((double)totalDocs / df);

        // walk the posting list and add this term's contribution
        PostingNode* p = getPostings(queryTerms[i]);
        while (p != nullptr) {
            scores[p->docID] += p->freq * idf;
            p = p->next;
        }
    }
    return scores;
}
