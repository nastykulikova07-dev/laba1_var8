#ifndef PARSER_H
#define PARSER_H

#include "CustomBase.h"
#include "Lexer.h"

struct ASTNode {
    MyString ruleName;
    MyString tokenText;
    int line;
    int pos;
    MyArray<ASTNode*> children;

    ASTNode(const char* name, int l = 0, int p = 0) : line(l), pos(p) {
        for (int i = 0; name[i] != '\0'; ++i) ruleName.append(name[i]);
    }

    ~ASTNode() {
        for (int i = 0; i < children.getSize(); ++i) {
            delete children[i];
        }
    }
};

class Parser {
private:
    Lexer* lexer;            
    Token currentTokenData; 
    int currentPos;     
    MyArray<MyString> errors;
    ASTNode* root;

    Token& currentToken();
    void advance();        
    void match(TokenType type);
    void addError(const char* msg);

    void parseFunction(ASTNode* node);
    void parseBegin(ASTNode* node);
    void parseEnd(ASTNode* node);
    void parseDescriptions(ASTNode* node);
    void parseOperators(ASTNode* node);
    void parseOp(ASTNode* node);
    void parseExpr(ASTNode* node);
    void parseSimpleExpr(ASTNode* node);
    void parseCondition(ASTNode* node);
    void parseVarList(ASTNode* node);

    void printTree(FILE* out, ASTNode* node, int depth);

public:
    Parser(Lexer* lex);
    ~Parser();
    void parse();
    void printResults(FILE* out);
    ASTNode* getAST() { return root; }
};

#endif