// avl.cpp
// AVL tree implementation: insert, search, rotations, traversal, cleanup.

#include "avl.h"
#include <iostream>

// height of a node (0 if null)
int height(AVLNode* node) {
    if (node == nullptr) return 0;
    return node->height;
}

// returns the bigger of two ints
int maxOf(int a, int b) {
    return (a > b) ? a : b;
}

// recomputes a node's height from its children
void updateHeight(AVLNode* node) {
    node->height = 1 + maxOf(height(node->left), height(node->right));
}

// height(left) - height(right); must stay in {-1, 0, 1}
int balanceFactor(AVLNode* node) {
    if (node == nullptr) return 0;
    return height(node->left) - height(node->right);
}

// fixes a left-heavy subtree
//   before:  y has left child x, x has children A and B, y has right child C
//   after:   x is the root, A stays on x's left, y moves to x's right,
//            and B becomes y's new left child (C stays on y's right)
AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* B = x->right;

    x->right = y;
    y->left = B;

    updateHeight(y);   // y is now below x, so update it first
    updateHeight(x);
    return x;          // x is the new root of this subtree
}

// fixes a right-heavy subtree (mirror of rotateRight)
AVLNode* rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* B = y->left;

    y->left = x;
    x->right = B;

    updateHeight(x);
    updateHeight(y);
    return y;
}

// creates a new tree node with a one-node posting list
AVLNode* newNode(string term, int docID) {
    PostingNode* p = new PostingNode;
    p->docID = docID;
    p->freq = 1;
    p->next = nullptr;

    AVLNode* node = new AVLNode;
    node->term = term;
    node->head = p;
    node->tail = p;
    node->height = 1;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

// inserts a new term (normal BST insert, then rebalance), returns new root
AVLNode* avlInsert(AVLNode* node, string term, int docID) {
    // 1. normal BST insert
    if (node == nullptr) return newNode(term, docID);

    if (term < node->term)
        node->left = avlInsert(node->left, term, docID);
    else if (term > node->term)
        node->right = avlInsert(node->right, term, docID);
    else
        return node;   // already exists (index.cpp checks this first anyway)

    // 2. update height of this ancestor
    updateHeight(node);

    // 3. check balance and fix with rotations
    int bf = balanceFactor(node);

    // LL case: inserted into left child's left side
    if (bf > 1 && term < node->left->term)
        return rotateRight(node);

    // RR case: inserted into right child's right side
    if (bf < -1 && term > node->right->term)
        return rotateLeft(node);

    // LR case: inserted into left child's right side
    if (bf > 1 && term > node->left->term) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // RL case: inserted into right child's left side
    if (bf < -1 && term < node->right->term) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;   // already balanced
}

// finds a term, or nullptr (standard BST search, iterative)
AVLNode* avlSearch(AVLNode* node, string term) {
    while (node != nullptr) {
        if (term == node->term) return node;
        if (term < node->term) node = node->left;
        else node = node->right;
    }
    return nullptr;
}

// prints terms alphabetically (left, node, right), 6 per line
void inorderPrint(AVLNode* node, int& count) {
    if (node == nullptr) return;
    inorderPrint(node->left, count);

    cout << node->term << "  ";
    count++;
    if (count % 6 == 0) cout << endl;

    inorderPrint(node->right, count);
}

// deletes all nodes and postings (post-order: children before parent)
void freeTree(AVLNode* node) {
    if (node == nullptr) return;
    freeTree(node->left);
    freeTree(node->right);

    PostingNode* p = node->head;
    while (p != nullptr) {
        PostingNode* nextNode = p->next;
        delete p;
        p = nextNode;
    }
    delete node;
}
