// tokenizer.h
// Turns raw text into a list of clean words (tokens) and loads the .txt files.
// Stop words are kept in a plain array with linear search: there are only ~30
// of them, so a tree or hash table would be overkill.

#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <string>
#include <vector>
using namespace std;

// lowercase, strip punctuation, split on spaces, drop stop words
vector<string> tokenize(string text);

// reads every .txt file in folder; returns how many documents were loaded
int loadDocuments(string folder, vector<string>& names, vector<string>& contents);

#endif
