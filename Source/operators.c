#include "operators.h"
#include "lexer.h"
#include <stdlib.h>

operatorEntry operatorTable[OPERATOR_COUNT] = {
    {'(', 0, 0},
    {')', 15, 0},
    {'!', 12, 1},
    {'~', 12, 1},
    {UNARY_MINUS_VAL, 12, 1},
    {PLUS_PLUS_VAL, 12, 1},
    {MINUS_MINUS_VAL, 12, 1},
    {CAST_VAL, 12, 1},
    {'*', 11, 0},
    {'/', 11, 0},
    {'%', 11, 0},
    {'+', 10, 0},
    {'-', 10, 0},
    {'<', 9, 0},
    {'>', 9, 0},
    {GREATER_EQ_VAL, 9, 0},
    {LESS_EQ_VAL, 9, 0},
    {EQ_EQ_VAL, 8, 0},
    {NOT_EQ_VAL, 8, 0},
    {'&', 7, 0},
    {'^', 6, 0},
    {'|', 5, 0},
    {AND_AND_VAL, 4, 0},
    {OR_OR_VAL, 3, 0},
    {'?', 2, 1},
    {':', 2, 1},
    {'=', 1, 1},
    {PLUS_EQ_VAL, 1, 1},
    {MINUS_EQ_VAL, 1, 1},
    {MULT_EQ_VAL, 1, 1},
    {DIV_EQ_VAL, 1, 1},
    {MOD_EQ_VAL, 1, 1},
    {BOOL_OP_VAL, 1, 1}
};

int searchOpTable(int op) {
    for (int i = 0; i < OPERATOR_COUNT; i++) {
        operatorEntry opE = operatorTable[i];
        if (opE.op == op) {
            return i;
        }
    }
    return -1;
}

opStack* createOpStack() {
    opStack* stack = malloc(sizeof(opStack));
    stack->size = INIT_OP_STACK_SIZE;
    stack->current = -1;
    stack->entries = malloc(sizeof(opStack) * INIT_OP_STACK_SIZE);
    return stack;
}

void deleteOpStack(opStack* stack) {
    free(stack->entries);
    free(stack);
}

void pushOpStack(opStack* stack, operatorEntry opE) {
    stack->current++;
    if (stack->current >= stack->size) {
        stack->size *= 2;
        stack->entries = realloc(stack->entries, sizeof(operatorEntry) * stack->size);
    }
    stack->entries[stack->current] = opE;
}

operatorEntry popOpStack(opStack* stack) {
    return stack->entries[stack->current--];
}

operatorEntry peekOpStack(opStack* stack) {
    return stack->entries[stack->current];
}