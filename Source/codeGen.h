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
void writeStatement(ASTNode* statement);
void writeBody(ASTNode* body);
void writeExpr(ASTNode* expr);
void writeLiteral(ASTNode* lit);
void writeVariable(ASTNode* var, int store);
void writeFunctionCall(ASTNode* call);
void writeAssignment(ASTNode* assign, int dup);
void writeUnaryOp(ASTNode* opNode);
void writeBinOp(ASTNode* opNode);
void writeArrayAlloc(ASTNode* node);
void writeLabel(int id);
void codeGenError(fproto, char* description);

#endif