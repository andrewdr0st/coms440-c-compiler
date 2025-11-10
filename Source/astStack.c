#include "astStack.h"
#include "abstractSyntaxTree.h"
#include <stdlib.h>

astStack* createAstStack() {
    astStack* stack = malloc(sizeof(astStack));
    stack->size = INIT_AST_STACK_SIZE;
    stack->current = -1;
    stack->nodes = malloc(sizeof(ASTNode*) * INIT_AST_STACK_SIZE);
    return stack;
}

void destroyAstStack(astStack* stack) {
    free(stack->nodes);
    free(stack);
}

void pushAstStack(astStack* stack, ASTNode* node) {
    stack->current++;
    if (stack->current >= stack->size) {
        stack->size *= 2;
        stack->nodes = realloc(stack->nodes, sizeof(ASTNode*) * stack->size);
    }
    stack->nodes[stack->current] = node;
}

ASTNode* popAstStack(astStack* stack) {
    if (stack->current < 0) {
        return NULL;
    }
    return stack->nodes[stack->current--];
}

ASTNode* peekAstStack(astStack* stack) {
    if (stack->current < 0) {
        return NULL;
    }
    return stack->nodes[stack->current];
}

ASTNode** convertAstStackToArray(astStack* stack) {
    if (stack->current < 0) {
        free(stack->nodes);
        free(stack);
        return NULL;
    }
    ASTNode** arr = realloc(stack->nodes, sizeof(ASTNode*) * (stack->current + 1));
    free(stack);
    return arr;
}