#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "CustomBase.h"

struct HashNode {
    MyString text;
    TokenType type;
    int index;
    HashNode* next;

    HashNode() : next(nullptr), index(-1), type(T_ERROR) {}
};

class HashTable {
private:
    HashNode** table;
    int tableSize;
    int count;

public:
    HashTable(int size = 1024);
    ~HashTable();
    int addOrGet(const MyString& text, TokenType type);
    void printToFile(FILE* out);
    int getCount() const { return count; }
};

#endif