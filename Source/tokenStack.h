#ifndef TOKEN_STACK_H
#define TOKEN_STACK_H

#define INIT_STACK_SIZE 10

typedef struct {
    int size;
    int current;
    int* stack;
} tokenStack;

tokenStack* createTokenStack();
void destroyTokenStack(tokenStack*);
void pushTokenStack(tokenStack*, int);
int popTokenStack(tokenStack*);
int peekTokenStack(tokenStack*);

#endif