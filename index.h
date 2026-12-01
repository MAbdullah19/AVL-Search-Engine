// index.h
// Inverted index: maps each term -> list of (docID, frequency).
// Built from an AVL tree (term dictionary) where every tree node owns a
// singly linked posting list. See avl.h for why each structure was chosen.

#ifndef INDEX_H
#define INDEX_H

#include <string>
#include "avl.h"
using namespace std;

void addTerm(string term, int docID);   // insert term into AVL, append to or increment its linked list
PostingNode* getPostings(string term);  // head of list, or nullptr
int docFrequency(string term);          // length of the list

int uniqueTermCount();                  // number of distinct terms in the index
int indexHeight();                      // height of the AVL tree
void printAllTerms();                   // in-order traversal (alphabetical)
void clearIndex();                      // frees all memory

#endif
