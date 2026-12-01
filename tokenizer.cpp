// tokenizer.cpp
// Tokenizer and document loader.

#include "tokenizer.h"
#include <fstream>
#include <dirent.h>

// Common words that carry no meaning for search.
const int STOP_COUNT = 30;
const string STOP_WORDS[STOP_COUNT] = {
    "the", "a", "an", "is", "and", "or", "of", "to", "in", "it",
    "on", "for", "with", "as", "at", "by", "be", "this", "that", "are",
    "was", "were", "from", "has", "have", "but", "not", "they", "its", "can"
};

// returns true if the word is in the stop word array (linear search)
bool isStopWord(string word) {
    for (int i = 0; i < STOP_COUNT; i++) {
        if (STOP_WORDS[i] == word) return true;
    }
    return false;
}

// lowercase, strip punctuation, split on spaces, drop stop words
vector<string> tokenize(string text) {
    vector<string> tokens;
    string current = "";

    // go one character past the end so the last word also gets saved
    for (int i = 0; i <= (int)text.length(); i++) {
        char c = (i < (int)text.length()) ? text[i] : ' ';

        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';   // make lowercase

        if (c >= 'a' && c <= 'z') {
            current += c;                               // letter: build the word
        } else {
            // any non-letter ends the current word
            if (current != "" && !isStopWord(current)) {
                tokens.push_back(current);
            }
            current = "";
        }
    }
    return tokens;
}

// returns true if the file name ends with ".txt"
bool endsWithTxt(string name) {
    int n = name.length();
    return n > 4 && name.substr(n - 4) == ".txt";
}

// reads a whole file into one string
string readFile(string path) {
    ifstream file(path.c_str());
    string text = "", line;
    while (getline(file, line)) {
        text += line + " ";
    }
    file.close();
    return text;
}

// sorts names alphabetically (insertion sort) so docIDs are the same on every OS
void sortByName(vector<string>& names, vector<string>& contents) {
    for (int i = 1; i < (int)names.size(); i++) {
        string keyName = names[i];
        string keyText = contents[i];
        int j = i - 1;
        while (j >= 0 && names[j] > keyName) {
            names[j + 1] = names[j];
            contents[j + 1] = contents[j];
            j--;
        }
        names[j + 1] = keyName;
        contents[j + 1] = keyText;
    }
}

// reads every .txt file in folder; returns how many documents were loaded
int loadDocuments(string folder, vector<string>& names, vector<string>& contents) {
    DIR* dir = opendir(folder.c_str());
    if (dir == nullptr) return 0;          // folder does not exist

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        string name = entry->d_name;
        if (endsWithTxt(name)) {
            names.push_back(name);
            contents.push_back(readFile(folder + "/" + name));
        }
    }
    closedir(dir);

    sortByName(names, contents);           // docID = position after sorting
    return names.size();
}
