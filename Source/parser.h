#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "abstractSyntaxTree.h"
#include "operators.h"
#include "astStack.h"
#include "types.h"
#include "codeGen.h"

programInfo parse(lexer*);
ASTNode* parseIdentifier(lexer*, int inStruct);
ASTNode* parseExpression(lexer*);
ASTNode* parseStatement(lexer*);
ASTNode* parseStatementBlock(lexer*);
ASTNode* parseFunction(lexer*);
ASTNode* parseVarDec(lexer*, typeInfo, char* ident, int depth);
void processOpStack(lexer*, opStack*, astStack*);
int checkType(lexer*);
typeInfo parseType(lexer*);
void checkAndConsumeChar(lexer*, char);
void parserError(lexer*, char* description);
void typeError(lexer*, char* description, char* issue);
void writeType(lexer*, ASTNode*);

#endif