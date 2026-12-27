#include "Lexer.h"

Lexer::Lexer(FILE* f, HashTable* ht) : file(f), hashTable(ht),
currentLine(1), currentPos(0), currentChar(' '), nextChar('\0'), hasLookahead(false) {
}

char Lexer::readChar() {
    if (hasLookahead) {
        hasLookahead = false;
        currentChar = nextChar;
        if (currentChar == '\n') {
            currentLine++;
            currentPos = 0;
        }
        else if (currentChar != '\0') {
            currentPos++;
        }
        return currentChar;
    }

    int c = fgetc(file);
    if (c == EOF) {
        currentChar = '\0';
        return '\0';
    }
    currentChar = (char)c;

    if ((unsigned char)currentChar == 0xEF || (unsigned char)currentChar == 0xBB || (unsigned char)currentChar == 0xBF) {
        return readChar();
    }

    if (currentChar == '\n') {
        currentLine++;
        currentPos = 0;
    }
    else {
        currentPos++;
    }
    return currentChar;
}

void Lexer::unreadChar(char c) {
    if (c == '\0') return;
    nextChar = c;
    hasLookahead = true;
    if (c == '\n') currentLine--;
    else if (currentPos > 0) currentPos--;
}

void Lexer::addError(const char* msg, int line, int pos) {
    MyString err;
    char buf[512];
    snprintf(buf, sizeof(buf), "Lexical error at line %d, pos %d: %s", line, pos, msg);
    for (int i = 0; buf[i] != '\0'; ++i) err.append(buf[i]);
    errors.push_back(err);
}

TokenType Lexer::checkKeyword(const MyString& text) {
    if (text.equals("int")) return T_INT_TYPE;
    if (text.equals("do")) return T_DO;
    if (text.equals("while")) return T_WHILE;
    if (text.equals("return")) return T_RETURN;
    return T_ID;
}

// Главная функция: возвращает ОДИН токен
Token Lexer::getNextToken() {
    enum State { START, IN_ID, IN_NUM, IN_ASSIGN, IN_NOT, IN_LT, IN_GT };
    State state = START;

    MyString currentLexeme;
    int lexLine = 1, lexPos = 0;
    Token resultToken;

    while (true) {
        if (state == START) {
            currentLexeme.clear();
            lexLine = currentLine;
            lexPos = currentPos;

            char c = readChar();
            if (c == '\0') {
                resultToken.type = T_EOF;
                resultToken.line = lexLine;
                resultToken.pos = lexPos;
                return resultToken;
            }
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') continue;

            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
                state = IN_ID;
                currentLexeme.append(c);
            }
            else if (c >= '0' && c <= '9') {
                state = IN_NUM;
                currentLexeme.append(c);
            }
            else if (c == '=') { state = IN_ASSIGN; }
            else if (c == '!') { state = IN_NOT; }
            else if (c == '<') { state = IN_LT; }
            else if (c == '>') { state = IN_GT; }
            else if (c == '+' || c == '-' || c == '{' || c == '}' || c == '(' || c == ')' || c == ';' || c == ',') {
                resultToken.type = (c == '+') ? T_PLUS : (c == '-') ? T_MINUS : (c == '{') ? T_LBRACE : (c == '}') ? T_RBRACE : (c == '(') ? T_LPAREN : (c == ')') ? T_RPAREN : (c == ';') ? T_SEMICOLON : T_COMMA;
                resultToken.text.append(c);
                resultToken.line = lexLine;
                resultToken.pos = lexPos;
                return resultToken;
            }
            else {
                char msg[128]; snprintf(msg, sizeof(msg), "Unexpected symbol '%c'", c);
                addError(msg, lexLine, lexPos);
                continue;
            }
        }
        else if (state == IN_ID) {
            char c = readChar();
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
                currentLexeme.append(c);
            }
            else if (c >= '0' && c <= '9') {
                char msg[256]; snprintf(msg, sizeof(msg), "Identifier '%s' must not contain digits ('%c' found)", currentLexeme.c_str(), c);
                addError(msg, lexLine, lexPos);
                char nc = c;
                while ((nc >= 'a' && nc <= 'z') || (nc >= 'A' && nc <= 'Z') || (nc >= '0' && nc <= '9')) nc = readChar();
                unreadChar(nc);
                resultToken.type = checkKeyword(currentLexeme);
                resultToken.text = currentLexeme;
                resultToken.line = lexLine;
                resultToken.pos = lexPos;
                resultToken.hashIndex = hashTable->addOrGet(currentLexeme, resultToken.type);
                return resultToken;
            }
            else {
                resultToken.type = checkKeyword(currentLexeme);
                resultToken.text = currentLexeme;
                resultToken.line = lexLine;
                resultToken.pos = lexPos;
                resultToken.hashIndex = hashTable->addOrGet(currentLexeme, resultToken.type);
                unreadChar(c);
                return resultToken;
            }
        }
        else if (state == IN_NUM) {
            char c = readChar();
            if (c >= '0' && c <= '9') {
                currentLexeme.append(c);
            }
            else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
                char msg[256]; snprintf(msg, sizeof(msg), "Identifier must not start with a digit ('%s%c...' found)", currentLexeme.c_str(), c);
                addError(msg, lexLine, lexPos);
                char nc = c;
                while ((nc >= 'a' && nc <= 'z') || (nc >= 'A' && nc <= 'Z') || (nc >= '0' && nc <= '9')) nc = readChar();
                unreadChar(nc);
                resultToken.type = T_INT_NUM;
                resultToken.text = currentLexeme;
                resultToken.line = lexLine;
                resultToken.pos = lexPos;
                return resultToken;
            }
            else {
                if (currentLexeme.getLength() > 1 && currentLexeme.c_str()[0] == '0') {
                    char msg[128]; snprintf(msg, sizeof(msg), "Number '%s' must not start with 0", currentLexeme.c_str());
                    addError(msg, lexLine, lexPos);
                }
                resultToken.type = T_INT_NUM;
                resultToken.text = currentLexeme;
                resultToken.line = lexLine;
                resultToken.pos = lexPos;
                unreadChar(c);
                return resultToken;
            }
        }
        else if (state == IN_ASSIGN) {
            char c = readChar();
            if (c == '=') {
                resultToken.type = T_EQ; resultToken.text.append('='); resultToken.text.append('=');
                resultToken.line = lexLine; resultToken.pos = lexPos;
                return resultToken;
            }
            else {
                resultToken.type = T_ASSIGN; resultToken.text.append('=');
                resultToken.line = lexLine; resultToken.pos = lexPos;
                unreadChar(c);
                return resultToken;
            }
        }
        else if (state == IN_NOT) {
            char c = readChar();
            if (c == '=') {
                resultToken.type = T_NEQ; resultToken.text.append('!'); resultToken.text.append('=');
                resultToken.line = lexLine; resultToken.pos = lexPos;
                return resultToken;
            }
            else {
                addError("Expected '=' after '!'", lexLine, lexPos);
                state = START; unreadChar(c);
            }
        }
        else if (state == IN_LT) {
            char c = readChar();
            if (c == '=') {
                resultToken.type = T_LTE; resultToken.text.append('<'); resultToken.text.append('=');
                resultToken.line = lexLine; resultToken.pos = lexPos;
                return resultToken;
            }
            else {
                resultToken.type = T_LT; resultToken.text.append('<');
                resultToken.line = lexLine; resultToken.pos = lexPos;
                unreadChar(c);
                return resultToken;
            }
        }
        else if (state == IN_GT) {
            char c = readChar();
            if (c == '=') {
                resultToken.type = T_GTE; resultToken.text.append('>'); resultToken.text.append('=');
                resultToken.line = lexLine; resultToken.pos = lexPos;
                return resultToken;
            }
            else {
                resultToken.type = T_GT; resultToken.text.append('>');
                resultToken.line = lexLine; resultToken.pos = lexPos;
                unreadChar(c);
                return resultToken;
            }
        }
    }
}

void Lexer::printErrors(FILE* out) {
    fprintf(out, "=== Lexical Errors ===\n");
    if (errors.getSize() == 0) fprintf(out, "No lexical errors found.\n");
    else for (int i = 0; i < errors.getSize(); ++i) fprintf(out, "%s\n", errors[i].c_str());
    fprintf(out, "\n");
}