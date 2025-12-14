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

protoTable* createProtoTable() {
    protoTable* pt = malloc(sizeof(protoTable));
    pt->maxSize = PROTO_TABLE_INIT_SIZE;
    pt->size = 0;
    pt->protos = malloc(sizeof(fproto) * pt->size);
    return pt;
}

int createProto(protoTable* pt, char* name, typeInfo returnType, typeInfo* paramTypes, int paramCount) {
    fproto p;
    p.name = name;
    p.returnType = returnType;
    p.paramTypes = paramTypes;
    p.paramCount = paramCount;
    p.defined = 0;
    int pos = pt->size;
    if (pt->size >= pt->maxSize) {
        pt->maxSize *= 2;
        pt->protos = realloc(pt->protos, sizeof(fproto) * pt->maxSize);
    }
    pt->protos[pos] = p;
    pt->size++;
    return pos;
}

int checkProtoTable(protoTable* pt, char* name) {
    for (int i = 0; i < pt->size; i++) {
        if (strcmp(name, pt->protos[i].name) == 0) {
            return i;
        }
    }
    return -1;
}