#include "Parser.h"

Parser::Parser(Lexer* lex) : lexer(lex), currentPos(0), root(new ASTNode("Function")) {
    advance(); // Читаем самый первый токен из файла через лексер
}

Parser::~Parser() { delete root; }

Token& Parser::currentToken() {
    return currentTokenData;
}

// Запрашивает следующий токен у лексера
void Parser::advance() {
    currentTokenData = lexer->getNextToken();
    currentPos++;
}

void Parser::match(TokenType type) {
    if (currentToken().type == type) {
        advance(); // Берем следующий токен
    }
    else {
        char msg[150];
        sprintf(msg, "Syntax error at line %d, pos %d: Expected %s, got %s (%s)",
            currentToken().line, currentToken().pos,
            getTokenTypeName(type), getTokenTypeName(currentToken().type),
            currentToken().text.c_str());
        addError(msg);

        // Восстановление: пропускаем токены до ; или }
        while (currentToken().type != T_SEMICOLON &&
            currentToken().type != T_RBRACE &&
            currentToken().type != T_EOF) {
            advance();
        }
        if (currentToken().type == T_SEMICOLON || currentToken().type == T_RBRACE) {
            advance();
        }
    }
}

void Parser::addError(const char* msg) {
    MyString err;
    for (int i = 0; msg[i] != '\0'; ++i) err.append(msg[i]);
    errors.push_back(err);
}

void Parser::parse() {
    parseFunction(root);
    if (currentToken().type != T_EOF) {
        addError("Syntax error: Unexpected tokens after end of program.");
    }
}

void Parser::parseFunction(ASTNode* node) {
    ASTNode* beginNode = new ASTNode("Begin", currentToken().line, currentToken().pos);
    ASTNode* descNode = new ASTNode("Descriptions", currentToken().line, currentToken().pos);
    ASTNode* opsNode = new ASTNode("Operators", currentToken().line, currentToken().pos);
    ASTNode* endNode = new ASTNode("End", currentToken().line, currentToken().pos);

    node->children.push_back(beginNode);
    node->children.push_back(descNode);
    node->children.push_back(opsNode);
    node->children.push_back(endNode);

    parseBegin(beginNode);
    parseDescriptions(descNode);
    parseOperators(opsNode);
    parseEnd(endNode);
}

void Parser::parseBegin(ASTNode* node) {
    match(T_INT_TYPE);
    match(T_ID);
    match(T_LPAREN);
    match(T_RPAREN);
    match(T_LBRACE);
}

void Parser::parseEnd(ASTNode* node) {
    match(T_RETURN);
    if (currentToken().type == T_ID) {
        ASTNode* retId = new ASTNode("Id", currentToken().line, currentToken().pos);
        retId->tokenText = currentToken().text;
        node->children.push_back(retId);
    }
    match(T_ID);
    match(T_SEMICOLON);
    match(T_RBRACE);
}

void Parser::parseDescriptions(ASTNode* node) {
    if (currentToken().type != T_INT_TYPE) {
        addError("Syntax error: Expected at least one description 'int ... ;' before operators");
        return;
    }

    ASTNode* descrNode = new ASTNode("Descr", currentToken().line, currentToken().pos);
    node->children.push_back(descrNode);

    match(T_INT_TYPE);

    ASTNode* varListNode = new ASTNode("VarList", currentToken().line, currentToken().pos);
    descrNode->children.push_back(varListNode);
    parseVarList(varListNode);

    match(T_SEMICOLON);

    if (currentToken().type == T_INT_TYPE) {
        parseDescriptions(node);
    }
}

void Parser::parseVarList(ASTNode* node) {
    ASTNode* idNode = new ASTNode("Id", currentToken().line, currentToken().pos);
    idNode->tokenText = currentToken().text;
    node->children.push_back(idNode);

    match(T_ID);
    if (currentToken().type == T_COMMA) {
        match(T_COMMA);
        parseVarList(node);
    }
}

void Parser::parseOperators(ASTNode* node) {
    if (!(currentToken().type == T_ID || currentToken().type == T_DO)) {
        char msg[150];
        sprintf(msg, "Syntax error at line %d, pos %d: Expected at least one operator (Id or 'do'), got %s",
            currentToken().line, currentToken().pos, getTokenTypeName(currentToken().type));
        addError(msg);
        return;
    }

    ASTNode* opNode = new ASTNode("Op", currentToken().line, currentToken().pos);
    node->children.push_back(opNode);
    parseOp(opNode);

    if (currentToken().type == T_ID || currentToken().type == T_DO) {
        parseOperators(node);
    }
}

void Parser::parseOp(ASTNode* node) {
    if (currentToken().type == T_ID) {
        ASTNode* lhsNode = new ASTNode("Id", currentToken().line, currentToken().pos);
        lhsNode->tokenText = currentToken().text;
        node->children.push_back(lhsNode);

        match(T_ID);
        match(T_ASSIGN);

        ASTNode* exprNode = new ASTNode("Expr", currentToken().line, currentToken().pos);
        node->children.push_back(exprNode);
        parseExpr(exprNode);

        match(T_SEMICOLON);
    }
    else if (currentToken().type == T_DO) {
        match(T_DO);
        match(T_LBRACE);

        ASTNode* innerOps = new ASTNode("Operators", currentToken().line, currentToken().pos);
        node->children.push_back(innerOps);
        if (currentToken().type == T_RBRACE) {
            char msg[150];
            sprintf(msg, "Syntax error at line %d, pos %d: Empty do-block is not allowed (expected at least one operator)",
                currentToken().line, currentToken().pos);
            addError(msg);
        }
        else {
            parseOperators(innerOps);
        }

        match(T_RBRACE);
        match(T_WHILE);
        match(T_LPAREN);

        ASTNode* condNode = new ASTNode("Condition", currentToken().line, currentToken().pos);
        node->children.push_back(condNode);
        parseCondition(condNode);

        match(T_RPAREN);
    }
}

void Parser::parseExpr(ASTNode* node) {
    ASTNode* simpleNode = new ASTNode("SimpleExpr", currentToken().line, currentToken().pos);
    node->children.push_back(simpleNode);
    parseSimpleExpr(simpleNode);

    if (currentToken().type == T_PLUS) {
        ASTNode* tailNode = new ASTNode("ExprTail", currentToken().line, currentToken().pos);
        tailNode->tokenText.append('+');
        node->children.push_back(tailNode);
        match(T_PLUS);
        parseExpr(tailNode);
    }
    else if (currentToken().type == T_MINUS) {
        ASTNode* tailNode = new ASTNode("ExprTail", currentToken().line, currentToken().pos);
        tailNode->tokenText.append('-');
        node->children.push_back(tailNode);
        match(T_MINUS);
        parseExpr(tailNode);
    }
}

void Parser::parseSimpleExpr(ASTNode* node) {
    if (currentToken().type == T_ID) {
        ASTNode* idNode = new ASTNode("Id", currentToken().line, currentToken().pos);
        idNode->tokenText = currentToken().text;
        node->children.push_back(idNode);
        match(T_ID);
    }
    else if (currentToken().type == T_INT_NUM) {
        ASTNode* numNode = new ASTNode("INT_NUM", currentToken().line, currentToken().pos);
        numNode->tokenText = currentToken().text;
        node->children.push_back(numNode);
        match(T_INT_NUM);
    }
    else if (currentToken().type == T_LPAREN) {
        match(T_LPAREN);
        parseExpr(node);
        match(T_RPAREN);
    }
    else {
        char msg[150];
        sprintf(msg, "Syntax error at line %d, pos %d: Expected Id, Const or '(', got %s (%s)",
            currentToken().line, currentToken().pos,
            getTokenTypeName(currentToken().type), currentToken().text.c_str());
        addError(msg);
        if (currentToken().type != T_EOF) advance();
    }
}

void Parser::parseCondition(ASTNode* node) {
    ASTNode* expr1 = new ASTNode("Expr", currentToken().line, currentToken().pos);
    node->children.push_back(expr1);
    parseExpr(expr1);

    if (currentToken().type == T_EQ || currentToken().type == T_NEQ ||
        currentToken().type == T_LT || currentToken().type == T_GT ||
        currentToken().type == T_LTE || currentToken().type == T_GTE) {
        node->tokenText = currentToken().text; // Сохраняем знак сравнения!
        advance();
        ASTNode* expr2 = new ASTNode("Expr", currentToken().line, currentToken().pos);
        node->children.push_back(expr2);
        parseExpr(expr2);
    }
    else {
        char msg[150];
        sprintf(msg, "Syntax error at line %d, pos %d: Expected relation operator (==, !=, <, >, <=, >=), got %s (%s)",
            currentToken().line, currentToken().pos,
            getTokenTypeName(currentToken().type), currentToken().text.c_str());
        addError(msg);
        if (currentToken().type != T_RPAREN && currentToken().type != T_SEMICOLON && currentToken().type != T_EOF) {
            advance();
        }
    }
}

void Parser::printTree(FILE* out, ASTNode* node, int depth) {
    for (int i = 0; i < depth; ++i) fprintf(out, "  ");
    fprintf(out, "%s", node->ruleName.c_str());
    if (node->tokenText.getLength() > 0) {
        fprintf(out, " [%s]", node->tokenText.c_str());
    }
    fprintf(out, "\n");
    for (int i = 0; i < node->children.getSize(); ++i) {
        printTree(out, node->children[i], depth + 1);
    }
}

void Parser::printResults(FILE* out) {
    fprintf(out, "=== Syntax Errors ===\n");
    if (errors.getSize() == 0) fprintf(out, "No syntax errors found.\n");
    else for (int i = 0; i < errors.getSize(); ++i) fprintf(out, "%s\n", errors[i].c_str());
    fprintf(out, "=====================\n\n");

    fprintf(out, "=== Parse Tree ===\n");
    printTree(out, root, 0);
    fprintf(out, "==================\n\n");
}