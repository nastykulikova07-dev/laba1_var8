#ifndef SEMANTICANALYZER_H
#define SEMANTICANALYZER_H

#include "CustomBase.h"
#include "Parser.h"

class SemanticAnalyzer {
private:
    ASTNode* ast;
    MyArray<MyString> errors;
    MyArray<MyString> declaredVars;

    void addError(const char* msg);
    bool isDeclared(const MyString& name);
    void collectDeclarations(ASTNode* node);
    void checkUsage(ASTNode* node);

    // Ìועמהû הכÿ ÎÏÇ
    void addToOPZ(MyArray<MyString>& opz, const MyString& str);
    void printPostfix(FILE* out, ASTNode* node, MyArray<MyString>& opzResult);
    void findAndPrintOps(FILE* out, ASTNode* node);

public:
    SemanticAnalyzer(ASTNode* root);
    void analyze();
    void printResults(FILE* out);
};

#endif