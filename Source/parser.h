#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "abstractSyntaxTree.h"
#include "operators.h"
#include "astStack.h"

ASTNode* parse(lexer*);
ASTNode* parseIdentifier(lexer*);
ASTNode* parseExpression(lexer*);
ASTNode* parseStatement(lexer*);
ASTNode* parseStatementBlock(lexer*);
ASTNode* parseFunction(lexer*);
ASTNode* parseVarDec(lexer*, char* ident, int scope);
void processOpStack(lexer*, opStack*, astStack*);
int checkType(lexer*);
char* parseType(lexer*);
void writeParser(lexer*, char*, char*);
void parserError(lexer*, char*);
void checkAndConsumeChar(lexer*, char);

#endif