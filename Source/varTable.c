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
    if (!vt) {
        return -1;
    }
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
    pt->protos = malloc(sizeof(fproto) * pt->maxSize);
    return pt;
}

int createProto(protoTable* pt, char* name, typeInfo returnType, typeInfo* paramTypes, int paramCount) {
    fproto p;
    p.name = name;
    p.returnType = returnType;
    p.paramTypes = paramTypes;
    p.paramCount = paramCount;
    p.defined = 0;
    p.locals = NULL;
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

void createLibProtos(protoTable* pt) {
    typeInfo voidReturn = {VOID_TYPE_ID, 0, 0};
    typeInfo intReturn = {INT_TYPE_ID, 0, 0};
    typeInfo floatReturn = {FLOAT_TYPE_ID, 0, 0};
    typeInfo strType = {CHAR_TYPE_ID, 1, 1};
    createProto(pt, "getchar", intReturn, NULL, 0);
    typeInfo* putcharParam = malloc(sizeof(typeInfo));
    putcharParam[0] = intReturn;
    createProto(pt, "putchar", intReturn, putcharParam, 1);
    createProto(pt, "getint", intReturn, NULL, 0);
    typeInfo* putintParam = malloc(sizeof(typeInfo));
    putintParam[0] = intReturn;
    createProto(pt, "putint", voidReturn, putintParam, 1);
    createProto(pt, "getfloat", floatReturn, NULL, 0);
    typeInfo* putfltParam = malloc(sizeof(typeInfo));
    putfltParam[0] = floatReturn;
    createProto(pt, "putfloat", voidReturn, putfltParam, 1);
    typeInfo* putstrParam = malloc(sizeof(typeInfo));
    putstrParam[0] = strType;
    createProto(pt, "putstring", voidReturn, putstrParam, 1);
}

structDefTable* createStructDefTable() {
    structDefTable* st = malloc(sizeof(structDefTable));
    st->maxSize = STRUCT_DEF_TABLE_INIT_SIZE;
    st->size = 0;
    st->defs = malloc(sizeof(structDef) * st->maxSize);
    return st;
}

int createStructDef(structDefTable* st, int typeId, typeInfo* memberTypes, char** memberIdents, int memberCount) {
    structDef s;
    s.typeId = typeId;
    s.memberTypes = memberTypes;
    s.memberIdents = memberIdents;
    s.memberCount = memberCount;
    int pos = st->size;
    if (st->size >= st->maxSize) {
        st->maxSize *= 2;
        st->defs = realloc(st->defs, sizeof(structDef) * st->maxSize);
    }
    st->defs[pos] = s;
    st->size++;
    return pos;
}

typeInfo checkStructMemberType(structDefTable* st, int structId, char* memberIdent) {
    typeInfo ti = {0, 0, 0};
    structId -= 4;
    if (structId >= st->size) {
        return ti;
    }
    structDef s = st->defs[structId];
    for (int i = 0; i < s.memberCount; i++) {
        if (strcmp(s.memberIdents[i], memberIdent) == 0) {
            return s.memberTypes[i];
        }
    }
    return ti;
}
