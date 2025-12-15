#include "codeGen.h"
#include "abstractSyntaxTree.h"
#include "types.h"
#include "varTable.h"
#include <stdio.h>
#include <string.h>

void generateCode(programInfo program, FILE* outfile, char* name) {
    char* dot = strrchr(name, '.');
    if (dot) *dot = '\0';
    fprintf(outfile, ".class public %s\n.super java/lang/Object\n\n", name);

    //global variable fields
    for (int i = 0; i < program.variables->size; i++) {
        fprintf(outfile, ".field public static %s %s\n", program.variables->idents[i], typeToJVM(program.variables->types[i]));
    }
    fprintf(outfile, "\n");



    //init function
    fprintf(outfile, ".method <init> : ()V\n.code stack 1 locals 1\naload_0\ninvokespecial Method java/lang/Object <init> ()V\nreturn\n.end code\n.end method\n\n");
    //java main
    fprintf(outfile, ".method public static main : ([Ljava/lang/String;)V\n.code stack 1 locals 1\n");
    fprintf(outfile, "invokestatic Method %s main ()I\n", name);
    fprintf(outfile, "invokestatic Method java/lang/System exit (I)V\nreturn\n.end code\n.end method\n");
}