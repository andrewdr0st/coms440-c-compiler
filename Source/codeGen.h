#ifndef CODE_GEN_H
#define CODE_GEN_H

#include <stdio.h>
#include "abstractSyntaxTree.h"
#include "varTable.h"

typedef struct {
    ASTNode* ast;
    varTable* variables;
    protoTable* protos;
} programInfo;

void generateCode(programInfo, FILE* outfile, char* name);
void writeFunction(ASTNode* func);
void writeSignature(fproto proto);
void writeExpr(ASTNode* expr);
void writeLiteral(ASTNode* lit);
void codeGenError(fproto, char* description);

#endif