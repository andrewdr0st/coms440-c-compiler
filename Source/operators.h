#ifndef OPERATORS_H
#define OPERATORS_H

#define OPERATOR_COUNT 33
#define INIT_OP_STACK_SIZE 10

typedef struct {
    int op;
    int priority;
    int rightAssociative;
} operatorEntry;

typedef struct {
    int size;
    int current;
    operatorEntry* entries;
} opStack;

operatorEntry operatorTable[OPERATOR_COUNT];

int searchOpTable(int);
opStack* createOpStack();
void deleteOpStack(opStack*);
void pushOpStack(opStack*, operatorEntry);
operatorEntry popOpStack(opStack*);
operatorEntry peekOpStack(opStack*);

#endif