#include "varTable.h"
#include "types.h"
#include <stdlib.h>
#include <string.h>

varTable* createVarTable() {
    varTable* vt = malloc(sizeof(varTable));
    vt->maxSize = VAR_TABLE_INIT_SIZE;
    vt->size = 0;
    vt->idents = malloc(sizeof(char*) * vt->maxSize);
    vt->types = malloc(sizeof(typeInfo) * vt->maxSize);
    return vt;
}

int checkVarTable(varTable* vt, char* ident) {
    for (int i = 0; i < vt->size; i++) {
        if (strcmp(ident, vt->idents[i]) == 0) {
            return i;
        }
    }
    return -1;
}

void addToVarTable(varTable* vt, char* ident, typeInfo ti) {
    if (vt->size >= vt->maxSize) {
        vt->maxSize *= 2;
        vt->idents = realloc(vt->idents, sizeof(char*) * vt->maxSize);
        vt->types = realloc(vt->types, sizeof(typeInfo) * vt->maxSize);
    }
    vt->idents[vt->size] = ident;
    vt->types[vt->size] = ti;
    vt->size++;
}

void clearVarTable(varTable* vt) {
    vt->size = 0;
}
