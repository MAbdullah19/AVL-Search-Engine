// main.cpp
// Console menu (the "frontend") that ties the pipeline together:
//   Documents -> Tokenizer -> Inverted Index (AVL + linked lists)
//             -> TF-IDF Ranker -> Min-Heap Top-K -> Results
//
// Run normally:            ./search
// One-shot (used by web):  ./search --query "machine learning"
//                          ./search --stats

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <chrono>
#include "tokenizer.h"
#include "index.h"
#include "ranker.h"
#include "heap.h"
using namespace std;

vector<string> docNames;      // docNames[docID] = file name
vector<string> docContents;   // docContents[docID] = file text
int totalDocs = 0;

// milliseconds elapsed since start
double msSince(chrono::high_resolution_clock::time_point start) {
    chrono::duration<double, milli> d = chrono::high_resolution_clock::now() - start;
    return d.count();
}

// loads all documents and adds every token to the inverted index
void buildIndex() {
    totalDocs = loadDocuments("data", docNames, docContents);
    for (int docID = 0; docID < totalDocs; docID++) {
        vector<string> words = tokenize(docContents[docID]);
        for (int i = 0; i < (int)words.size(); i++) {
            addTerm(words[i], docID);
        }
    }
}

// runs the full pipeline for one query and returns the top results
vector<pair<int,double> > runSearch(string query) {
    vector<string> terms = tokenize(query);
    vector<double> scores = scoreQuery(terms, totalDocs);

    heapClear();
    for (int docID = 0; docID < totalDocs; docID++) {
        if (scores[docID] > 0) heapPush(docID, scores[docID]);
    }
    return getTopK();
}

// asks for a query, searches and prints results with timing
void searchMenu() {
    cout << "Enter query: ";
    string query;
    getline(cin, query);

    if (tokenize(query).size() == 0) {
        cout << "Empty query (or only stop words). Please type some keywords." << endl;
        return;
    }

    chrono::high_resolution_clock::time_point start = chrono::high_resolution_clock::now();
    vector<pair<int,double> > results = runSearch(query);
    double ms = msSince(start);

    if (results.size() == 0) {
        cout << "No results found." << endl;
    } else {
        cout << endl << "Top results:" << endl;
        for (int i = 0; i < (int)results.size(); i++) {
            cout << i + 1 << ". " << left << setw(26) << docNames[results[i].first]
                 << "(score: " << fixed << setprecision(2) << results[i].second << ")" << endl;
        }
    }
    cout << "Query time: " << fixed << setprecision(3) << ms << " ms" << endl;
}

// prints document count, unique terms and AVL height
void statsMenu() {
    cout << "Documents indexed : " << totalDocs << endl;
    cout << "Unique terms      : " << uniqueTermCount() << endl;
    cout << "AVL tree height   : " << indexHeight() << endl;
    cout << "(A perfectly balanced tree with " << uniqueTermCount()
         << " nodes would have height about log2(n) + 1.)" << endl;
}

// one-shot mode for the web frontend: prints "time" line then "name<TAB>score" lines
void queryMode(string query) {
    chrono::high_resolution_clock::time_point start = chrono::high_resolution_clock::now();
    vector<pair<int,double> > results = runSearch(query);
    double ms = msSince(start);

    cout << fixed << setprecision(4);
    cout << "TIME\t" << ms << endl;
    for (int i = 0; i < (int)results.size(); i++) {
        cout << docNames[results[i].first] << "\t" << results[i].second << endl;
    }
}

// program entry: build index, then menu loop (or one-shot query mode)
int main(int argc, char* argv[]) {
    chrono::high_resolution_clock::time_point start = chrono::high_resolution_clock::now();
    buildIndex();
    double buildMs = msSince(start);

    // one-shot modes used by frontend/server.py
    if (argc == 3 && string(argv[1]) == "--query") {
        queryMode(argv[2]);
        clearIndex();
        return 0;
    }
    if (argc == 2 && string(argv[1]) == "--stats") {
        cout << "DOCS\t" << totalDocs << endl;
        cout << "TERMS\t" << uniqueTermCount() << endl;
        cout << "HEIGHT\t" << indexHeight() << endl;
        cout << "BUILD\t" << fixed << setprecision(3) << buildMs << endl;
        clearIndex();
        return 0;
    }

    cout << "==============================" << endl;
    cout << "        SEARCH ENGINE" << endl;
    cout << "==============================" << endl;

    if (totalDocs == 0) {
        cout << "No .txt files found in the data/ folder. Exiting." << endl;
        return 1;
    }
    cout << "Indexed " << totalDocs << " documents, " << uniqueTermCount() << " unique terms." << endl;
    cout << "Indexing took " << fixed << setprecision(3) << buildMs << " ms" << endl;

    while (true) {
        cout << endl;
        cout << "1. Search" << endl;
        cout << "2. Show all indexed terms (alphabetical)" << endl;
        cout << "3. Show index stats" << endl;
        cout << "4. Exit" << endl;
        cout << "> ";

        string choice;
        if (!getline(cin, choice)) break;   // end of input (Ctrl+Z / Ctrl+D)

        if (choice == "1") searchMenu();
        else if (choice == "2") printAllTerms();
        else if (choice == "3") statsMenu();
        else if (choice == "4") break;
        else cout << "Invalid choice. Please enter 1, 2, 3 or 4." << endl;
    }

    clearIndex();   // free the AVL tree and all posting lists
    cout << "Goodbye!" << endl;
    return 0;
}
