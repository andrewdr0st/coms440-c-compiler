#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "abstractSyntaxTree.h"
#include "operators.h"
#include "astStack.h"

ASTNode* parse(lexer*);
ASTNode* parseIdentifier(lexer*);
ASTNode* parseExpression(lexer*);
void processOpStack(lexer*, opStack*, astStack*);
void writeParser(lexer*);
void parserError(lexer*, char*);

#endif