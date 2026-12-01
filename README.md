# Search Engine (C++ DSA Project)

A small command-line search engine. It reads every `.txt` file in `data/`, builds an
**inverted index**, and for any query returns the **top 5 documents ranked by TF-IDF**.

```
Documents -> Tokenizer -> Inverted Index (AVL tree + linked lists) -> TF-IDF Ranker -> Min-Heap Top-K -> Results
```

---

## 1. Problem definition

**Problem.** Finding which documents are relevant to a few keywords. Scanning every
document word by word for every query is slow and gives no ranking. Every search box
(library catalogues, course portals, file explorers) solves this with an index.

| | |
|---|---|
| **Input** | A folder of `.txt` files (`data/`), then queries typed by the user |
| **Output** | Up to 5 file names, best first, each with a relevance score; query time in ms |
| **Operations** | 1) build index from documents, 2) search a query (rank + top-K), 3) list all terms alphabetically, 4) show index stats (docs, unique terms, AVL height) |
| **Assumptions** | English text, documents fit in memory, documents don't change while running |
| **Boundaries** | No phrase search ("exact words in order"), no stemming (`computer` != `computers`), no spelling correction, only letters a-z are kept |

**Source.** Inverted index + TF-IDF is the standard approach described in
Manning, Raghavan and Schütze, *Introduction to Information Retrieval* (Ch. 1, 6).
We adapted it to use the structures from our course (AVL tree, linked list, heap)
instead of library containers.

---

## 2. How to build and run

Requires `g++` (C++11).

```bash
cd search_engine
make                 # Windows (MinGW): mingw32-make
./search             # Windows: search.exe
```

Or without make:

```bash
g++ -std=c++11 -Wall *.cpp -o search
```

Run it **from the `search_engine` folder** so it can find `data/`.

### Optional: browser frontend

```bash
python frontend/server.py
```
Open <http://127.0.0.1:8000> (use this, not `localhost`). The Python file only *calls our C++ program*
(`search --query "words"`) and shows its output as a web page. All searching
is still done in C++.

---

## 3. Files

| File | What it does |
|---|---|
| `tokenizer.h/.cpp` | Loads `.txt` files, lowercases, removes punctuation and stop words |
| `avl.h/.cpp` | AVL tree: insert, search, rotations (LL, RR, LR, RL), in-order print, free |
| `index.h/.cpp` | Inverted index: `addTerm`, `getPostings`, `docFrequency` |
| `ranker.h/.cpp` | TF-IDF scoring into a `scores[N]` array |
| `heap.h/.cpp` | Array-based min-heap that keeps the top K = 5 |
| `main.cpp` | Menu, timing, and `--query` / `--stats` modes for the web frontend |
| `frontend/` | Optional `index.html` + `server.py` |
| `data/` | 10 sample documents on different topics with overlapping words |

---

## 4. Why these data structures?

| Component | Structure | Why |
|---|---|---|
| Stop words | Plain array, linear search | Only 30 words, so anything fancier is pointless |
| Term dictionary | **AVL tree** | O(log n) search/insert **guaranteed** (self-balancing), and it keeps words sorted |
| Posting list | **Singly linked list with tail pointer** | We only ever append, so append is O(1); no wasted space or resizing |
| Scores | Plain array `scores[N]` | docIDs are 0..N-1, so `scores[docID] += ...` is O(1) |
| Top-K | **Array min-heap, size K** | Root = worst of the current top 5; each new document costs O(log K) |

### AVL tree vs. alternatives
- **vs. plain BST:** if words arrive in sorted order (`ant, bee, cat, ...`) a BST
  becomes a straight line -> O(n) search. AVL rotates to stay balanced -> O(log n).
- **vs. hash table:** hash lookup is O(1) *on average* but O(n) in the worst case
  (many collisions) and the keys are in no order. AVL is O(log n) *worst case* and
  gives the alphabetical term list (menu option 2) for free with in-order traversal.
- **Benefit:** guaranteed speed + sorted order. **Limitation:** slower than a hash
  table on average, and more code (rotations) to get right.

### Min-heap vs. sorting
Sorting all M scored documents is O(M log M). The heap never holds more than K
items, so it is O(M log K). With K = 5 that's almost linear.
**Limitation:** K is fixed at compile time; ties are returned in no particular order.

### Linked list vs. array for postings
A dynamic array would need resizing/copying; the list never copies.
**Limitation:** no random access (we never need it, because we always walk the whole list).

---

## 5. Algorithms (pseudocode)

**Build index**
```
for each document d (docID 0..N-1):
    for each word w in tokenize(text of d):
        addTerm(w, docID)

addTerm(w, docID):
    node = AVL search(w)
    if node is null:            insert w into AVL with list [(docID, 1)]
    else if node.tail.docID == docID:   node.tail.freq++
    else:                       append (docID, 1) after node.tail; move tail
```
Because documents are processed in docID order, a word's postings for the current
document can only be at the tail. That's why checking `tail` is enough.

**AVL insert**
```
normal BST insert, then on the way back up:
    update height
    bf = height(left) - height(right)
    bf > 1  and key < left.key   -> LL: rotateRight(node)
    bf < -1 and key > right.key  -> RR: rotateLeft(node)
    bf > 1  and key > left.key   -> LR: rotateLeft(left), then rotateRight(node)
    bf < -1 and key < right.key  -> RL: rotateRight(right), then rotateLeft(node)
```

**Search**
```
terms  = tokenize(query)
scores = array of N zeros
for each term t:
    df = docFrequency(t); if df == 0 skip
    idf = log(N / df)
    for each posting (docID, freq) of t:  scores[docID] += freq * idf
for each docID with scores[docID] > 0:  heapPush(docID, score)   // pops min if size > K
return getTopK()   // extract-min K times, then reverse -> best first
```

---

## 6. Dry trace

Three tiny documents (we ran exactly this to check):

| docID | file | text |
|---|---|---|
| 0 | d0.txt | `ant cat bee` |
| 1 | d1.txt | `cat dog cat` |
| 2 | d2.txt | `dog eel ant` |

**Building the AVL tree + postings**

| Step | Action | Tree after (root first) | Notes |
|---|---|---|---|
| 1 | insert `ant` (d0) | `ant` | |
| 2 | insert `cat` (d0) | `ant` -> right `cat` | bf(ant) = -1, OK |
| 3 | insert `bee` (d0) | `ant` -> right `cat` -> left `bee` | bf(ant) = -2, `bee` < `cat` so **RL case** |
| | rotateRight(cat), rotateLeft(ant) | `bee` (left `ant`, right `cat`) | balanced, height 2 |
| 4 | `cat` (d1) exists, tail docID 0 != 1 | - | append -> cat: (0,1)->(1,1) |
| 5 | insert `dog` (d1) | `cat` gets right child `dog` | bf(bee) = -1, OK |
| 6 | `cat` (d1) again, tail docID = 1 | - | **freq++** -> cat: (0,1)->(1,2) |
| 7 | `dog` (d2) exists | - | append -> dog: (1,1)->(2,1) |
| 8 | insert `eel` (d2) | `cat` -> right `dog` -> right `eel` | bf(cat) = -2, `eel` > `dog` so **RR case** |
| | rotateLeft(cat) | `dog` (left `cat`, right `eel`) under `bee` | |
| 9 | `ant` (d2) exists | - | append -> ant: (0,1)->(2,1) |

Final index (height 3, verified with menu option 3):
```
        bee  [(0,1)]
       /    \
  ant         dog  [(1,1)->(2,1)]
[(0,1)->(2,1)] /   \
           cat     eel  [(2,1)]
   [(0,1)->(1,2)]
```

**Query `cat eel`** (N = 3)

| term | df | idf = ln(3/df) | postings | scores after |
|---|---|---|---|---|
| cat | 2 | 0.405 | d0 x1, d1 x2 | [0.405, 0.811, 0] |
| eel | 1 | 1.099 | d2 x1 | [0.405, 0.811, 1.099] |

**Heap** (shown with K = 2 to demonstrate eviction; real program uses K = 5):
push d0(0.405) -> `[d0]`; push d1(0.811) -> `[d0, d1]`; push d2(1.099) -> size 3 > K ->
removeMin drops d0 -> `[d1, d2]`. getTopK extracts d1 then d2, reverses ->
**1. d2 (1.10), 2. d1 (0.81)**. With K = 5 the actual program prints
d2 1.0986, d1 0.8109, d0 0.4055, which matches the trace.

---

## 7. Tests (actual output from our program)

| # | Type | Input | Expected | Actual | Pass |
|---|---|---|---|---|---|
| 1 | Normal | `machine learning` | machine_learning.txt first | machine_learning 5.97, health 1.61, music 1.61, space 1.61, history_of_computing 0.69 | Pass |
| 2 | Normal | `pakistan floods` | climate (both words) above cricket (one word) | climate 6.21, cricket 1.61 | Pass |
| 3 | Case/punctuation | `MACHINE, Learning!!` | same as test 1 | identical to test 1 | Pass |
| 4 | Boundary: > K matches | `data pakistan music` (8 docs match) | only 5 shown, lowest dropped | music 9.21, machine_learning 3.47, data_structures 2.77, computer_networks 2.08, cricket 1.61 (climate, space, health dropped) | Pass |
| 5 | Unsuccessful | `zebra` | "No results found." | No results found. | Pass |
| 6 | Boundary: empty | `` (just Enter) / spaces | warning, no search | "Empty query (or only stop words)..." | Pass |
| 7 | Boundary: stop words only | `the and of` | treated as empty | "Empty query (or only stop words)..." | Pass |
| 8 | Invalid menu input | `abc`, `9`, empty line | error message, menu shown again | "Invalid choice. Please enter 1, 2, 3 or 4." | Pass |
| 9 | AVL balance | menu 3 | height about log2(366), so 9 to 11 | 366 terms, height 10 | Pass |
| 10 | Rotation cases | dry-trace docs | RL and RR rotations, height 3 | ant bee cat dog eel, height 3 | Pass |
| 11 | Duplicate query word | `cricket cricket` | (shows a limitation) | cricket 13.82 = 2 x 6.91, word counted twice | Known issue |

---

## 8. Complexity

Let **n** = unique terms, **T** = total words in all documents, **N** = number of documents,
**q** = query terms, **P** = sum of posting-list lengths of the query terms,
**M** = documents with score > 0, **K** = 5.

| Operation | Time | Notes |
|---|---|---|
| AVL search / insert | O(log n) | worst case too, which is the point of AVL |
| Posting append / freq++ | O(1) | thanks to the tail pointer |
| Build whole index | O(T log n) | one AVL search per word |
| `docFrequency(term)` | O(log n + df) | search + walk list |
| Scoring a query | O(q log n + P) | "sum of posting lengths" |
| Top-K with heap | O(M log K) | vs. O(M log M) for sorting |
| Print all terms | O(n) | in-order traversal |
| Stop-word check | O(30) = O(1) | linear search over fixed array |

**Space:** O(n) AVL nodes + O(total postings) list nodes (<= T) + O(N) scores + O(K) heap.

---

## 9. Evaluation

**Achieves:** correct TF-IDF ranking, guaranteed O(log n) term lookup, sorted vocabulary,
fast top-K, no library containers for the core structures, no memory leaks (`clearIndex`
frees the AVL tree and all lists on exit).

**Limitations**
- Repeated query words are counted twice (test 11).
- No stemming: `computer` and `computers` are different terms.
- A word that appears in **every** document gets idf = log(1) = 0, so it never scores.
- Single letters (e.g. the `s` from `Babbage's`) become terms.
- Index is rebuilt every time the program starts (not saved to disk).
- `docFrequency` walks the list every time; it could be stored in the AVL node.

**Realistic improvement:** remove duplicate query terms before scoring and store `df`
inside each AVL node (increment when a new posting is appended), making
`docFrequency` O(log n) instead of O(log n + df).

---

## 10. Contribution and sources

| Member | Part |
|---|---|
| Muhammad Abdullah (553410) | `tokenizer.h/.cpp`, sample documents in `data/`, test table |
| Ahmad Ali (547376) | `avl.h/.cpp` (insert, rotations, traversal), dry trace |
| Muhammad Haris Aziz (552577) | `index.h/.cpp`, `ranker.h/.cpp` (inverted index + TF-IDF), complexity analysis |
| Muhammad Abdullah Wasim (571332) | `heap.h/.cpp`, `main.cpp` menu + timing, `frontend/`, Makefile |

Every member must be able to explain **all** files, not only their own.

**Sources:** Manning, Raghavan and Schütze, *Introduction to Information Retrieval*
(Cambridge, 2008), Ch. 1 & 6; course lecture notes on AVL trees, linked lists and heaps.

**AI assistance:** _(to be filled in by the team: which parts were AI-assisted and how we
checked them, for example by running every test in Section 7 and redoing the dry trace by hand)_.
