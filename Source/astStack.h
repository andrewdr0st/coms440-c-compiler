#ifndef AST_STACK_H
#define AST_STACK_H

#include "abstractSyntaxTree.h"

#define INIT_AST_STACK_SIZE 10

typedef struct {
    int size;
    int current;
    ASTNode** nodes;
} astStack;

astStack* createAstStack();
void destroyAstStack(astStack*);
void pushAstStack(astStack*, ASTNode*);
ASTNode* popAstStack(astStack*);
ASTNode* peekAstStack(astStack*);
ASTNode** convertAstStackToArray(astStack*);

#endif