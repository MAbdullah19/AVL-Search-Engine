# Makefile for the Mini Search Engine
# On Windows (MinGW) run:  mingw32-make
# On Linux / macOS run:    make

CXX = g++
CXXFLAGS = -std=c++11 -Wall

SRCS = main.cpp tokenizer.cpp avl.cpp index.cpp ranker.cpp heap.cpp

search: $(SRCS) tokenizer.h avl.h index.h ranker.h heap.h
	$(CXX) $(CXXFLAGS) $(SRCS) -o search

clean:
	rm -f search search.exe
