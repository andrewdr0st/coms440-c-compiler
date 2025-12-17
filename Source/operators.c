#include "operators.h"
#include "lexer.h"
#include "types.h"
#include <stdlib.h>

operatorEntry operatorTable[OPERATOR_COUNT] = {
    {'(', 0, 0, 0, 0, 0},
    {')', 15, 0, 0, 0, 0},
    {'!', 12, 1, 1, NUMERIC_TYPE_ID, CHAR_TYPE_ID},
    {'~', 12, 1, 1, INTEGER_TYPE_ID, INTEGER_TYPE_ID},
    {UNARY_MINUS_VAL, 12, 1, 1, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {PLUS_PLUS_VAL, 12, 1, 1, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {MINUS_MINUS_VAL, 12, 1, 1, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {CHAR_CAST_VAL, 12, 1, 1, NUMERIC_TYPE_ID, CHAR_TYPE_ID},
    {INT_CAST_VAL, 12, 1, 1, NUMERIC_TYPE_ID, INT_TYPE_ID},
    {FLOAT_CAST_VAL, 12, 1, 1, NUMERIC_TYPE_ID, FLOAT_TYPE_ID},
    {'*', 11, 0, 2, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {'/', 11, 0, 2, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {'%', 11, 0, 2, INTEGER_TYPE_ID, INTEGER_TYPE_ID},
    {'+', 10, 0, 2, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {'-', 10, 0, 2, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {'<', 9, 0, 2, NUMERIC_TYPE_ID, CHAR_TYPE_ID},
    {'>', 9, 0, 2, NUMERIC_TYPE_ID, CHAR_TYPE_ID},
    {GREATER_EQ_VAL, 9, 0, 2, NUMERIC_TYPE_ID, CHAR_TYPE_ID},
    {LESS_EQ_VAL, 9, 0, 2, NUMERIC_TYPE_ID, CHAR_TYPE_ID},
    {EQ_EQ_VAL, 8, 0, 2, NUMERIC_TYPE_ID, CHAR_TYPE_ID},
    {NOT_EQ_VAL, 8, 0, 2, NUMERIC_TYPE_ID, CHAR_TYPE_ID},
    {'&', 7, 0, 2, INTEGER_TYPE_ID, INTEGER_TYPE_ID},
    {'^', 6, 0, 2, INTEGER_TYPE_ID, INTEGER_TYPE_ID},
    {'|', 5, 0, 2, INTEGER_TYPE_ID, INTEGER_TYPE_ID},
    {AND_AND_VAL, 4, 0, 2, NUMERIC_TYPE_ID, CHAR_TYPE_ID},
    {OR_OR_VAL, 3, 0, 2, NUMERIC_TYPE_ID, CHAR_TYPE_ID},
    {'?', 2, 1, 3, NUMERIC_TYPE_ID, ANY_TYPE_ID},
    {':', 2, 1, 3, ANY_TYPE_ID, ANY_TYPE_ID},
    {'=', 1, 1, 0, ANY_TYPE_ID, ANY_TYPE_ID},
    {PLUS_EQ_VAL, 1, 1, 0, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {MINUS_EQ_VAL, 1, 1, 0, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {MULT_EQ_VAL, 1, 1, 0, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {DIV_EQ_VAL, 1, 1, 0, NUMERIC_TYPE_ID, NUMERIC_TYPE_ID},
    {MOD_EQ_VAL, 1, 1, 0, INTEGER_TYPE_ID, INTEGER_TYPE_ID},
    {BOOL_OP_VAL, 1, 1, 0, 0, 0}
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

operatorEntry getOp(int op) {
    int idx = searchOpTable(op);
    return operatorTable[idx];
}

opStack* createOpStack() {
    opStack* stack = malloc(sizeof(opStack));
    stack->size = INIT_OP_STACK_SIZE;
    stack->current = -1;
    stack->entries = malloc(sizeof(operatorEntry) * INIT_OP_STACK_SIZE);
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
    if (stack->current < 0) {
        operatorEntry empty = {'$', -1, 0, 0};
        return empty;
    }
    return stack->entries[stack->current--];
}

operatorEntry peekOpStack(opStack* stack) {
    if (stack->current < 0) {
        operatorEntry empty = {'$', -1, 0, 0};
        return empty;
    }
    return stack->entries[stack->current];
}