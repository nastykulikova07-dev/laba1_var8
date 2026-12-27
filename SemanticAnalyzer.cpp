#include "SemanticAnalyzer.h"

SemanticAnalyzer::SemanticAnalyzer(ASTNode* root) : ast(root) {}

void SemanticAnalyzer::addError(const char* msg) {
    MyString err;
    for (int i = 0; msg[i] != '\0'; ++i) err.append(msg[i]);
    errors.push_back(err);
}

bool SemanticAnalyzer::isDeclared(const MyString& name) {
    for (int i = 0; i < declaredVars.getSize(); ++i) {
        if (declaredVars[i].equals(name.c_str())) return true;
    }
    return false;
}

void SemanticAnalyzer::collectDeclarations(ASTNode* node) {
    if (node->ruleName.equals("VarList")) {
        for (int i = 0; i < node->children.getSize(); ++i) {
            ASTNode* child = node->children[i];
            if (child->ruleName.equals("Id") && child->tokenText.getLength() > 0) {
                if (isDeclared(child->tokenText)) {
                    char msg[150];
                    sprintf(msg, "Semantic error at line %d, pos %d: Variable '%s' is already declared",
                        child->line, child->pos, child->tokenText.c_str());
                    addError(msg);
                }
                else {
                    declaredVars.push_back(child->tokenText);
                }
            }
        }
    }
    for (int i = 0; i < node->children.getSize(); ++i) {
        collectDeclarations(node->children[i]);
    }
}

void SemanticAnalyzer::checkUsage(ASTNode* node) {
    if (node->ruleName.equals("Id") && node->tokenText.getLength() > 0) {
        if (!isDeclared(node->tokenText)) {
            char msg[150];
            sprintf(msg, "Semantic error at line %d, pos %d: Variable '%s' is not declared",
                node->line, node->pos, node->tokenText.c_str());
            addError(msg);
        }
    }
    for (int i = 0; i < node->children.getSize(); ++i) {
        checkUsage(node->children[i]);
    }
}

void SemanticAnalyzer::analyze() {
    collectDeclarations(ast);
    checkUsage(ast);
}

void SemanticAnalyzer::addToOPZ(MyArray<MyString>& opz, const MyString& str) {
    opz.push_back(str);
}

void SemanticAnalyzer::printPostfix(FILE* out, ASTNode* node, MyArray<MyString>& opzResult) {
    if (!node) return;

    if (node->ruleName.equals("INT_NUM")) {
        addToOPZ(opzResult, node->tokenText);
    }
    else if (node->ruleName.equals("Id")) {
        addToOPZ(opzResult, node->tokenText);
    }
    else if (node->ruleName.equals("ExprTail")) {
        for (int i = 0; i < node->children.getSize(); ++i) {
            printPostfix(out, node->children[i], opzResult);
        }
        if (node->tokenText.getLength() > 0) {
            addToOPZ(opzResult, node->tokenText);
        }
    }
    else if (node->ruleName.equals("Condition")) {
        if (node->children.getSize() >= 1) {
            printPostfix(out, node->children[0], opzResult);
        }
        if (node->children.getSize() >= 2) {
            printPostfix(out, node->children[1], opzResult);
        }
        if (node->tokenText.getLength() > 0) {
            addToOPZ(opzResult, node->tokenText);
        }
    }
    else {
        for (int i = 0; i < node->children.getSize(); ++i) {
            printPostfix(out, node->children[i], opzResult);
        }
    }
}

void printOPZResult(FILE* out, MyArray<MyString>& opzResult) {
    for (int k = 0; k < opzResult.getSize(); ++k) {
        fprintf(out, "%s ", opzResult[k].c_str());
    }
    fprintf(out, "\n");
}

int labelCounter = 1;

void SemanticAnalyzer::findAndPrintOps(FILE* out, ASTNode* node) {
    if (!node) return;

    if (node->ruleName.equals("Op")) {
        if (node->children.getSize() >= 2 && node->children[0]->ruleName.equals("Id")) {
            ASTNode* lhsNode = node->children[0];
            ASTNode* exprNode = node->children[1];

            MyArray<MyString> opzResult;
            addToOPZ(opzResult, lhsNode->tokenText);
            printPostfix(out, exprNode, opzResult);

            MyString eqSign;
            eqSign.append('=');
            addToOPZ(opzResult, eqSign);

            printOPZResult(out, opzResult);
        }
        // ветка для ду вайл, которая генерирует метку л1 начало цикла
        else if (node->children.getSize() >= 2 && node->children[0]->ruleName.equals("Operators") && node->children[1]->ruleName.equals("Condition")) {
            ASTNode* innerOps = node->children[0];
            ASTNode* condNode = node->children[1];

            char labelStr[32];
            sprintf(labelStr, "L%d", labelCounter);
            labelCounter++;

            fprintf(out, "%s:\n", labelStr);

            for (int i = 0; i < innerOps->children.getSize(); ++i) {
                findAndPrintOps(out, innerOps->children[i]);
            }

            MyArray<MyString> condOPZ;
            printPostfix(out, condNode, condOPZ);
            printOPZResult(out, condOPZ);

            fprintf(out, "%s BT\n", labelStr);
        }
    }

    if (!node->ruleName.equals("Op")) {
        for (int i = 0; i < node->children.getSize(); ++i) {
            findAndPrintOps(out, node->children[i]);
        }
    }
}

void printDeclarationsPostfix(FILE* out, ASTNode* node) {
    if (!node) return;

    if (node->ruleName.equals("Descr")) {
        ASTNode* varList = nullptr;
        for (int i = 0; i < node->children.getSize(); ++i) {
            if (node->children[i]->ruleName.equals("VarList")) {
                varList = node->children[i];
                break;
            }
        }

        if (varList) {
            MyArray<MyString> names;
            struct Collector {
                static void collect(ASTNode* n, MyArray<MyString>& res) {
                    if (n->ruleName.equals("Id")) {
                        res.push_back(n->tokenText);
                    }
                    for (int k = 0; k < n->children.getSize(); ++k) {
                        collect(n->children[k], res);
                    }
                }
            };
            Collector::collect(varList, names);

            for (int k = 0; k < names.getSize(); ++k) {
                fprintf(out, "%s int DECL\n", names[k].c_str());
            }
        }
    }

    for (int i = 0; i < node->children.getSize(); ++i) {
        printDeclarationsPostfix(out, node->children[i]);
    }
}

void printReturnPostfix(FILE* out, ASTNode* node) {
    if (!node) return;

    if (node->ruleName.equals("End")) {
        if (node->children.getSize() > 0 && node->children[0]->ruleName.equals("Id")) {
            fprintf(out, "%s RETURN\n", node->children[0]->tokenText.c_str());
        }
        return;
    }

    for (int i = 0; i < node->children.getSize(); ++i) {
        printReturnPostfix(out, node->children[i]);
    }
}

void SemanticAnalyzer::printResults(FILE* out) {
    fprintf(out, "=== Semantic Errors ===\n");
    if (errors.getSize() == 0) fprintf(out, "No semantic errors found.\n");
    else for (int i = 0; i < errors.getSize(); ++i) fprintf(out, "%s\n", errors[i].c_str());
    fprintf(out, "=======================\n\n");

    fprintf(out, "=== Postfix Notation (RPN) ===\n");

    printDeclarationsPostfix(out, ast);
    findAndPrintOps(out, ast);
    printReturnPostfix(out, ast);

    fprintf(out, "==============================\n");
}