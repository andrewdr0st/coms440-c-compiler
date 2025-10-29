#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "abstractSyntaxTree.h"

ASTNode* parseIdentifier(lexer*);
ASTNode* parseExpression(lexer*);
void writeParser(lexer*);
void parserError(lexer*, char*);

#endif