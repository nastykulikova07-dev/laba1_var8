#include "HashTable.h"

HashTable::HashTable(int size) : tableSize(size), count(0) {
    table = new HashNode * [tableSize];
    for (int i = 0; i < tableSize; ++i) table[i] = nullptr;
}

HashTable::~HashTable() {
    for (int i = 0; i < tableSize; ++i) {
        HashNode* current = table[i];
        while (current) {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] table;
}

int HashTable::addOrGet(const MyString& text, TokenType type) {
    unsigned long h = text.hash() % tableSize;
    HashNode* current = table[h];

    while (current) {
        if (current->text.equals(text.c_str())) {
            return current->index;
        }
        current = current->next;
    }

    if (count >= tableSize * 0.8) {
        fprintf(stderr, "Warning: Hash table is getting full.\n");
    }

    HashNode* newNode = new HashNode();
    newNode->text = text;
    newNode->type = type;
    newNode->index = count;
    newNode->next = table[h];
    table[h] = newNode;
    count++;

    return newNode->index;
}

void HashTable::printToFile(FILE* out) {
    fprintf(out, "Type | Lexeme | Index\n");
    for (int i = 0; i < tableSize; ++i) {
        HashNode* current = table[i];
        while (current) {
            const char* typeStr = getTokenTypeName(current->type);
            fprintf(out, "%s | %s | %d\n", typeStr, current->text.c_str(), current->index);
            current = current->next;
        }
    }
    fprintf(out, "\n");
}