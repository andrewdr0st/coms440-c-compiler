#ifndef VAR_TABLE_H
#define VAR_TABLE_H

#include "types.h"

#define VAR_TABLE_INIT_SIZE 16
#define PROTO_TABLE_INIT_SIZE 16
#define STRUCT_DEF_TABLE_INIT_SIZE 8

typedef struct {
    char** idents;
    typeInfo* types;
    int size;
    int maxSize;
    int vStart;
} varTable;

typedef struct {
    char* name;
    typeInfo returnType;
    typeInfo* paramTypes;
    int paramCount;
    int defined;
    varTable* locals;
} fproto;

typedef struct {
    fproto* protos;
    int size;
    int maxSize;
} protoTable;

typedef struct {
    int typeId;
    typeInfo* memberTypes;
    char** memberIdents;
    int memberCount;
} structDef;

typedef struct {
    structDef* defs;
    int size;
    int maxSize;
} structDefTable;

varTable* createVarTable();
int checkVarTable(varTable*, char* ident);
void addToVarTable(varTable*, char* ident, typeInfo ti);
void clearVarTable(varTable*);
protoTable* createProtoTable();
int createProto(protoTable*, char* name, typeInfo returnType, typeInfo* paramTypes, int paramCount);
int checkProtoTable(protoTable*, char* name);
void createLibProtos(protoTable*);
structDefTable* createStructDefTable();
int createStructDef(structDefTable*, int typeId, typeInfo* memberTypes, char** memberIdents, int memberCount);
typeInfo checkStructMemberType(structDefTable*, int structId, char* memberIdent);

#endif