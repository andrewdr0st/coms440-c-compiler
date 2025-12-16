#include "codeGen.h"
#include "abstractSyntaxTree.h"
#include "types.h"
#include "varTable.h"
#include <stdio.h>
#include <string.h>

#define STACK_COUNT 4

programInfo program;
FILE* outfile;
char* filename;

void generateCode(programInfo p, FILE* o, char* name) {
    program = p;
    outfile = o;
    char* dot = strrchr(name, '.');
    if (dot) *dot = '\0';
    filename = name;
    fprintf(outfile, ".class public %s\n.super java/lang/Object\n\n", filename);

    //global variable fields
    for (int i = 0; i < program.variables->size; i++) {
        fprintf(outfile, ".field public static %s %s\n", program.variables->idents[i], typeToJVM(program.variables->types[i]));
    }
    fprintf(outfile, "\n");

    for (int i = 0; i < program.ast->node.program.count; i++) {
        ASTNode* node = program.ast->node.program.nodes[i];
        if (node->nodeType == FUNCTION_DEF) {
            writeFunction(node);
        }
    }

    //init function
    fprintf(outfile, ".method <init> : ()V\n.code stack 1 locals 1\naload_0\ninvokespecial Method java/lang/Object <init> ()V\nreturn\n.end code\n.end method\n\n");
    //java main
    fprintf(outfile, ".method public static main : ([Ljava/lang/String;)V\n.code stack 1 locals 1\n");
    fprintf(outfile, "invokestatic Method %s main ()I\n", filename);
    fprintf(outfile, "invokestatic Method java/lang/System exit (I)V\nreturn\n.end code\n.end method\n");
}

void writeFunction(ASTNode* func) {
    fproto proto = program.protos->protos[func->node.functionDef.protoId];
    int localCount = proto.locals->size - proto.paramCount;
    fprintf(outfile, ".method public static %s : ", proto.name);
    writeSignature(proto);
    fprintf(outfile, "\t.code stack %d locals %d\n", STACK_COUNT, localCount);


    fprintf(outfile, "\t.end code\n.end method\n\n");
}

void writeSignature(fproto proto) {
    fprintf(outfile, "(");
    for (int i = 0; i < proto.paramCount; i++) {
        fprintf(outfile, typeToJVM(proto.paramTypes[i]));
    }
    fprintf(outfile, ")%s\n", typeToJVM(proto.returnType));
}
