#ifndef VAR_TABLE_H
#define VAR_TABLE_H

#include "types.h"

#define VAR_TABLE_INIT_SIZE 16
#define PROTO_TABLE_INIT_SIZE 16

typedef struct {
    char** idents;
    typeInfo* types;
    int size;
    int maxSize;
} varTable;

typedef struct {
    char* name;
    typeInfo returnType;
    typeInfo* paramTypes;
    int paramCount;
    int defined;
} fproto;

typedef struct {
    fproto* protos;
    int size;
    int maxSize;
} protoTable;

typedef struct {
    char* name;
    typeInfo* memberTypes;
    char** memberIdents;
    int memberCount;
} structDef;

varTable* createVarTable();
int checkVarTable(varTable*, char* ident);
void addToVarTable(varTable*, char* ident, typeInfo ti);
void clearVarTable(varTable*);
protoTable* createProtoTable();
int createProto(protoTable*, char* name, typeInfo returnType, typeInfo* paramTypes, int paramCount);
int checkProtoTable(protoTable*, char* name);

#endif