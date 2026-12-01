// index.cpp
// Inverted index built on top of the AVL tree.

#include "index.h"
#include <iostream>

AVLNode* root = nullptr;   // root of the term dictionary
int termCount = 0;         // number of unique terms

// insert term into AVL, append to or increment its linked list
void addTerm(string term, int docID) {
    AVLNode* node = avlSearch(root, term);

    if (node == nullptr) {
        // new word: create an AVL node with a one-node posting list
        root = avlInsert(root, term, docID);
        termCount++;
    } else if (node->tail->docID == docID) {
        // word seen again in the same document: just count it
        node->tail->freq++;
    } else {
        // word seen in a new document: append a posting at the tail, O(1)
        PostingNode* p = new PostingNode;
        p->docID = docID;
        p->freq = 1;
        p->next = nullptr;
        node->tail->next = p;
        node->tail = p;
    }
}

// head of list, or nullptr
PostingNode* getPostings(string term) {
    AVLNode* node = avlSearch(root, term);
    if (node == nullptr) return nullptr;
    return node->head;
}

// length of the list = number of documents that contain the term
int docFrequency(string term) {
    int count = 0;
    PostingNode* p = getPostings(term);
    while (p != nullptr) {
        count++;
        p = p->next;
    }
    return count;
}

// number of distinct terms in the index
int uniqueTermCount() {
    return termCount;
}

// height of the AVL tree
int indexHeight() {
    return height(root);
}

// in-order traversal (alphabetical)
void printAllTerms() {
    int count = 0;
    inorderPrint(root, count);
    cout << endl << "(" << count << " terms)" << endl;
}

// frees all memory
void clearIndex() {
    freeTree(root);
    root = nullptr;
    termCount = 0;
}
