// avl.h
// AVL tree used as the term dictionary of the inverted index.
// Why AVL? It is a self-balancing BST, so search and insert are always
// O(log n) even if words arrive in sorted order (a plain BST would become
// a linked list, O(n)). It also keeps terms in alphabetical order, so an
// in-order traversal prints the whole vocabulary sorted for free.

#ifndef AVL_H
#define AVL_H

#include <string>
using namespace std;

// One entry in a posting list: "term appears freq times in document docID".
// Why a singly linked list? Postings are only ever appended (documents are
// read in docID order), so with a tail pointer each append is O(1) and we
// never need random access.
struct PostingNode {
    int docID;
    int freq;
    PostingNode* next;
};

// One node of the AVL tree = one unique term + its posting list.
struct AVLNode {
    string term;
    PostingNode* head;   // first posting
    PostingNode* tail;   // last posting (for O(1) append)
    int height;
    AVLNode* left;
    AVLNode* right;
};

int height(AVLNode* node);                                // height of a node (0 if null)
int balanceFactor(AVLNode* node);                         // height(left) - height(right)
AVLNode* rotateRight(AVLNode* y);                         // fixes a left-heavy subtree
AVLNode* rotateLeft(AVLNode* x);                          // fixes a right-heavy subtree
AVLNode* avlInsert(AVLNode* node, string term, int docID);// inserts a new term, returns new root
AVLNode* avlSearch(AVLNode* node, string term);           // finds a term, or nullptr
void inorderPrint(AVLNode* node, int& count);             // prints terms alphabetically
void freeTree(AVLNode* node);                             // deletes all nodes and postings

#endif
