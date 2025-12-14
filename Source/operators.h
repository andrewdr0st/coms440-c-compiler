#ifndef OPERATORS_H
#define OPERATORS_H

#define OPERATOR_COUNT 33
#define INIT_OP_STACK_SIZE 10

typedef struct {
    int op;
    int priority;
    int rightAssociative;
    int operands;
    int inType;
    int outType;
} operatorEntry;

typedef struct {
    int size;
    int current;
    operatorEntry* entries;
} opStack;

int searchOpTable(int);
operatorEntry getOp(int);
opStack* createOpStack();
void deleteOpStack(opStack*);
void pushOpStack(opStack*, operatorEntry);
operatorEntry popOpStack(opStack*);
operatorEntry peekOpStack(opStack*);

#endif