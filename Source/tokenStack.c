#include "tokenStack.h"
#include <stdlib.h>

tokenStack* createTokenStack() {
    tokenStack* ts = malloc(sizeof(tokenStack));
    ts->stack = malloc(sizeof(int) * INIT_STACK_SIZE);
    ts->size = INIT_STACK_SIZE;
    ts->current = -1;
    return ts;
}

void deleteTokenStack(tokenStack* ts) {
    free(ts->stack);
    free(ts);
} 

void pushTokenStack(tokenStack* ts, int t) {
    ts->current++;
    if (ts->current >= ts->size) {
        ts->stack = realloc(ts->stack, sizeof(int) * ts->size * 2);
    }
    ts->stack[ts->current] = t;
}

int popTokenStack(tokenStack* ts) {
    if (ts->current < 0) {
        return -1;
    }
    return ts->stack[ts->current--];
}

int peekTokenStack(tokenStack* ts) {
    if (ts->current < 0) {
        return -1;
    }
    return ts->stack[ts->current];
}
