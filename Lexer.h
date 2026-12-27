#ifndef LEXER_H
#define LEXER_H

#include "CustomBase.h"
#include "HashTable.h"

class Lexer {
private:
    FILE* file;
    HashTable* hashTable;
    MyArray<MyString> errors;

    int currentLine;
    int currentPos;
    char currentChar;
    bool hasLookahead;
    char nextChar;

    char readChar();
    void unreadChar(char c);
    void addError(const char* msg, int line, int pos);
    TokenType checkKeyword(const MyString& text);

public:
    Lexer(FILE* f, HashTable* ht);

    // Главный метод: выдает следующий токен (читает из файла "на лету")
    Token getNextToken();

    void printErrors(FILE* out); // Выводим ошибки отдельно
    const MyArray<MyString>& getErrors() const { return errors; }
};

#endif