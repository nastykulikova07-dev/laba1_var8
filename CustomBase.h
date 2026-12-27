#ifndef CUSTOMBASE_H
#define CUSTOMBASE_H

#include <cstdio>
#include <cstring>

// Типы токенов 
enum TokenType { // способ дать имена целым числам (константный перечислитель)
    T_ID, T_INT_NUM, T_INT_TYPE,
    T_DO, T_WHILE, T_RETURN,
    T_ASSIGN, T_PLUS, T_MINUS,
    T_EQ, T_NEQ, T_LT, T_GT, T_LTE, T_GTE,
    T_LBRACE, T_RBRACE, T_LPAREN, T_RPAREN,
    T_SEMICOLON, T_COMMA,
    T_EOF, T_ERROR
};

// Функция для получения имени типа токена (для вывода)
inline const char* getTokenTypeName(TokenType type) {
    switch (type) {
    case T_ID: return "ID";
    case T_INT_NUM: return "INT_NUM";
    case T_INT_TYPE: return "KEYWORD";
    case T_DO: return "KEYWORD";
    case T_WHILE: return "KEYWORD";
    case T_RETURN: return "KEYWORD";
    case T_ASSIGN: return "ASSIGN";
    case T_PLUS: return "PLUS";
    case T_MINUS: return "MINUS";
    case T_EQ: return "EQ";
    case T_NEQ: return "NEQ";
    case T_LT: return "LT";
    case T_GT: return "GT";
    case T_LTE: return "LTE";
    case T_GTE: return "GTE";
    case T_LBRACE: return "LBRACE";
    case T_RBRACE: return "RBRACE";
    case T_LPAREN: return "LPAREN";
    case T_RPAREN: return "RPAREN";
    case T_SEMICOLON: return "SEMICOLON";
    case T_COMMA: return "COMMA";
    case T_EOF: return "EOF";
    case T_ERROR: return "ERROR";
    }
    return "UNKNOWN";
}

// реализация строки
class MyString {
private:
    char* data;
    int length;
    int capacity;

    void resize(int newCap) {
        char* newData = new char[newCap];
        if (data) {
            for (int i = 0; i < length; ++i) newData[i] = data[i];
            delete[] data;
        }
        data = newData;
        capacity = newCap;
    }

public:
    MyString() : data(nullptr), length(0), capacity(0) {}

    MyString(const MyString& other) : data(nullptr), length(0), capacity(0) {
        if (other.length > 0) {
            resize(other.capacity);
            for (int i = 0; i < other.length; ++i) data[i] = other.data[i];
            length = other.length;
            data[length] = '\0'; 
        }
    }

    ~MyString() { delete[] data; }

    MyString& operator=(const MyString& other) {
        if (this != &other) {
            delete[] data;
            data = nullptr;
            length = 0;
            capacity = 0;
            if (other.length > 0) {
                resize(other.capacity);
                for (int i = 0; i < other.length; ++i) data[i] = other.data[i];
                length = other.length;
                data[length] = '\0'; 
            }
        }
        return *this;
    }

    void append(char c) {
        if (length + 1 >= capacity) resize(capacity == 0 ? 8 : capacity * 2);
        data[length++] = c;
        data[length] = '\0';
    }

    void clear() {
        length = 0;
        if (data) data[0] = '\0';
    }

    const char* c_str() const { return data ? data : ""; }
    int getLength() const { return length; }

    bool equals(const char* str) const {
        return strcmp(c_str(), str) == 0;
    }

    unsigned long hash() const {
        unsigned long h = 0;
        for (int i = 0; i < length; ++i) h = h * 31 + (unsigned char)data[i];
        return h;
    }
};

// реализация динамического массива
template <typename T>
class MyArray {
private:
    T* data;
    int size;
    int capacity;

public:
    MyArray() : data(nullptr), size(0), capacity(0) {}
    ~MyArray() { delete[] data; }

    void push_back(const T& val) {
        if (size >= capacity) {
            int newCap = capacity == 0 ? 4 : capacity * 2;
            T* newData = new T[newCap];
            for (int i = 0; i < size; ++i) newData[i] = data[i];
            delete[] data;
            data = newData;
            capacity = newCap;
        }
        data[size++] = val;
    }

    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }
    int getSize() const { return size; }
};

// Структура токена
struct Token {
    TokenType type;
    MyString text;
    int line;
    int pos;
    int hashIndex;

    Token() : type(T_EOF), line(0), pos(0), hashIndex(-1) {}
};

#endif