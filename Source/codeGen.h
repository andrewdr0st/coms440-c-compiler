#ifndef CODE_GEN_H
#define CODE_GEN_H

#include <stdio.h>
#include "abstractSyntaxTree.h"
#include "varTable.h"

typedef struct {
    ASTNode* ast;
    varTable* variables;
} programInfo;

void generateCode(programInfo, FILE* outfile, char* name);

#endif