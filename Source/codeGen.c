#include "codeGen.h"
#include "abstractSyntaxTree.h"
#include "types.h"
#include "varTable.h"
#include "lexer.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define STACK_COUNT 32

programInfo program;
FILE* outfile;
char* outfilename;
char* filename;
varTable* localTable;
int curLabel;
int loopStartLabel;
int loopEndLabel;

void generateCode(programInfo p, FILE* o, char* name) {
    program = p;
    outfile = o;
    outfilename = name;
    name = strdup(name);
    char* dot = strrchr(name, '.');
    if (dot) *dot = '\0';
    filename = name;
    fprintf(outfile, ".class public %s\n.super java/lang/Object\n\n", filename);

    //global variable fields
    for (int i = 0; i < program.variables->size; i++) {
        fprintf(outfile, ".field public static %s %s\n", program.variables->idents[i], typeToJVM(program.variables->types[i]));
    }
    fprintf(outfile, "\n");

    curLabel = 0;
    loopStartLabel = 0;
    loopEndLabel = 0;
    for (int i = 0; i < program.ast->node.program.count; i++) {
        ASTNode* node = program.ast->node.program.nodes[i];
        if (!node) {
            continue;
        } else if (node->nodeType == FUNCTION_DEF) {
            writeFunction(node);
            curLabel = 0;
            loopStartLabel = 0;
            loopEndLabel = 0;
        }
    }

    int foundAssign = 0;
    for (int i = 0; i < program.ast->node.program.count; i++) {
        ASTNode* node = program.ast->node.program.nodes[i];
        if (!node) {
            continue;
        } if (node->nodeType == VAR_DEC) {
            for (int j = 0; j < node->node.varDec.count; j++) {
                ASTNode* a = node->node.varDec.decList[j];
                if (!foundAssign && (a->nodeType == ASSIGNMENT || a->nodeType == VAR_DEC_ARRAY)) {
                    foundAssign = 1;
                    fprintf(outfile, ".method <clinit> : ()V\n.code stack %d locals 0\n", STACK_COUNT);
                }
                if (a->nodeType == ASSIGNMENT) {
                    writeAssignment(a, 0);
                } else if (a->nodeType == VAR_DEC_ARRAY) {
                    writeArrayAlloc(a);
                }
            }
        }
    }
    if (foundAssign) {
        fprintf(outfile, "\treturn\n.end code\n.end method\n\n");
    }

    //init function
    fprintf(outfile, ".method <init> : ()V\n.code stack 1 locals 1\naload_0\ninvokespecial Method java/lang/Object <init> ()V\nreturn\n.end code\n.end method\n\n");
    //java main
    fprintf(outfile, ".method public static main : ([Ljava/lang/String;)V\n.code stack 1 locals 1\n");
    fprintf(outfile, "invokestatic Method %s main ()I\n", filename);
    fprintf(outfile, "invokestatic Method java/lang/System exit (I)V\nreturn\n.end code\n.end method\n");
    free(name);
}

void writeFunction(ASTNode* func) {
    fproto proto = program.protos->protos[func->node.functionDef.protoId];
    localTable = proto.locals;
    fprintf(outfile, ".method public static %s : ", proto.name);
    writeSignature(proto);
    fprintf(outfile, ".code stack %d locals %d\n", STACK_COUNT, localTable->size);

    ASTNode* body = func->node.functionDef.body;
    int foundReturn = 0;
    for (int i = 0; i < body->node.statementBlock.count; i++) {
        ASTNode* statement = body->node.statementBlock.statements[i];
        if (!statement) {
            continue;
        } else if (statement->nodeType == RETURN) {
            writeExpr(statement->node.returnStatement.value);
            if (statement->type.isArray) {
                fprintf(outfile, "\tareturn\n");
            } else if (statement->type.t == CHAR_TYPE_ID || statement->type.t == INT_TYPE_ID) {
                fprintf(outfile, "\tireturn\n");
            } else if (statement->type.t == FLOAT_TYPE_ID) {
                fprintf(outfile, "\tfreturn\n");
            } else {
                fprintf(outfile, "\treturn\n");
            }
            foundReturn = 1;
            break;
        } else if (statement->nodeType == VAR_DEC) {
            for (int i = 0; i < statement->node.varDec.count; i++) {
                ASTNode* a = statement->node.varDec.decList[i];
                if (!a) {
                    continue;
                }
                if (a->nodeType == ASSIGNMENT) {
                    writeAssignment(a, 0);
                } else if (a->nodeType == VAR_DEC_ARRAY) {
                    writeArrayAlloc(a);
                }
            }
        } else {
            writeStatement(statement);
        }
    }
    if (!foundReturn) {
        if (proto.returnType.t == 0) {
            fprintf(outfile, "\treturn\n");
        } else {
            codeGenError(proto, "is missing return statement");
        }
    }

    fprintf(outfile, ".end code\n.end method\n\n");
}

void writeSignature(fproto proto) {
    fprintf(outfile, "(");
    for (int i = 0; i < proto.paramCount; i++) {
        fprintf(outfile, typeToJVM(proto.paramTypes[i]));
    }
    fprintf(outfile, ")%s\n", typeToJVM(proto.returnType));
}

void writeStatement(ASTNode* statement) {
    if (statement->nodeType == ASSIGNMENT) {
        writeAssignment(statement, 0);
    } else if (statement->nodeType == IF) {
        writeExpr(statement->node.ifStatement.condition);
        int endLabel = curLabel++;
        fprintf(outfile, "\tifeq ");
        writeLabel(endLabel);
        fprintf(outfile, "\n");
        writeBody(statement->node.ifStatement.body);
        writeLabel(endLabel);
        fprintf(outfile, ":\n");
    } else if (statement->nodeType == IF_ELSE) {
        writeExpr(statement->node.ifElseStatement.condition);
        int endLabel = curLabel++;
        int elseLabel = curLabel++;
        fprintf(outfile, "\tifeq ");
        writeLabel(elseLabel);
        fprintf(outfile, "\n");
        writeBody(statement->node.ifElseStatement.ifBody);
        fprintf(outfile, "\tgoto ");
        writeLabel(endLabel);
        fprintf(outfile, "\n");
        writeLabel(elseLabel);
        fprintf(outfile, ":\n");
        writeBody(statement->node.ifElseStatement.elseBody);
        writeLabel(endLabel);
        fprintf(outfile, ":\n");
    } else if (statement->nodeType == WHILE) {
        int saveStart = loopStartLabel;
        int saveEnd = loopEndLabel;
        loopStartLabel = curLabel++;
        loopEndLabel = curLabel++;
        writeLabel(loopStartLabel);
        fprintf(outfile, ":\n");
        writeExpr(statement->node.whileLoop.condition);
        fprintf(outfile, "\tifeq ");
        writeLabel(loopEndLabel);
        fprintf(outfile, "\n");
        writeBody(statement->node.whileLoop.body);
        fprintf(outfile, "\tgoto ");
        writeLabel(loopStartLabel);
        fprintf(outfile, "\n");
        writeLabel(loopEndLabel);
        fprintf(outfile, ":\n");
        loopStartLabel = saveStart;
        loopEndLabel = saveEnd;
    } else if (statement->nodeType == DO_WHILE) {
        int saveStart = loopStartLabel;
        int saveEnd = loopEndLabel;
        loopStartLabel = curLabel++;
        loopEndLabel = curLabel++;
        writeLabel(loopStartLabel);
        fprintf(outfile, ":\n");
        writeBody(statement->node.whileLoop.body);
        writeExpr(statement->node.whileLoop.condition);
        fprintf(outfile, "\tifne ");
        writeLabel(loopStartLabel);
        fprintf(outfile, "\n");
        writeLabel(loopEndLabel);
        fprintf(outfile, ":\n");
        loopStartLabel = saveStart;
        loopEndLabel = saveEnd;
    } else if (statement->nodeType == FOR) {
        int saveStart = loopStartLabel;
        int saveEnd = loopEndLabel;
        loopStartLabel = curLabel++;
        loopEndLabel = curLabel++;
        if (statement->node.forLoop.expr1) {
            writeExpr(statement->node.forLoop.expr1);
        }
        writeLabel(loopStartLabel);
        fprintf(outfile, ":\n");
        if (statement->node.forLoop.expr2) {
            writeExpr(statement->node.forLoop.expr2);
            fprintf(outfile, "\tifeq ");
            writeLabel(loopEndLabel);
            fprintf(outfile, "\n");
        }
        writeBody(statement->node.forLoop.body);
        if (statement->node.forLoop.expr3 && statement->node.forLoop.expr3->nodeType == ASSIGNMENT) {
            writeAssignment(statement->node.forLoop.expr3, 0);
        } else {
            writeExpr(statement->node.forLoop.expr3);
        }
        fprintf(outfile, "\tgoto ");
        writeLabel(loopStartLabel);
        fprintf(outfile, "\n");
        writeLabel(loopEndLabel);
        fprintf(outfile, ":\n");
        loopStartLabel = saveStart;
        loopEndLabel = saveEnd;
    } else if (statement->nodeType == CONTROL_FLOW) {
        fprintf(outfile, "\tgoto ");
        if (statement->node.controlFlow.type == CONTINUE_VAL) {
            writeLabel(loopStartLabel);
        } else {
            writeLabel(loopEndLabel);
        }
        fprintf(outfile, "\n");
    } else if (statement->nodeType == RETURN) {
        writeExpr(statement->node.returnStatement.value);
        if (statement->type.isArray) {
            fprintf(outfile, "\tareturn\n");
        } else if (statement->type.t == CHAR_TYPE_ID || statement->type.t == INT_TYPE_ID) {
            fprintf(outfile, "\tireturn\n");
        } else if (statement->type.t == FLOAT_TYPE_ID) {
            fprintf(outfile, "\tfreturn\n");
        } else {
            fprintf(outfile, "\treturn\n");
        }
    } else {
        writeExpr(statement);
    }
}

void writeBody(ASTNode* body) {
    for (int i = 0; i < body->node.statementBlock.count; i++) {
        ASTNode* s = body->node.statementBlock.statements[i];
        if (s) {
            writeStatement(s);
        }
    }
}

void writeExpr(ASTNode* expr) {
    if (!expr) {
        return;
    } else if (expr->nodeType == LITERAL) {
        writeLiteral(expr);
    } else if (expr->nodeType == VAR || expr->nodeType == ARRAY_ACCESS) {
        writeVariable(expr, 0);
    } else if (expr->nodeType == FUNCTION_CALL) {
        writeFunctionCall(expr);
    } else if (expr->nodeType == UNARY_OP) {
        writeUnaryOp(expr);
    } else if (expr->nodeType == BINARY_OP) {
        writeBinOp(expr);
    } else if (expr->nodeType == ASSIGNMENT) {
        writeAssignment(expr, 1);
    } else if (expr->nodeType == TERNARY_OP) {
        writeExpr(expr->node.ternaryOp.left);
        int tLabel = curLabel++;
        int fLabel = curLabel++;
        fprintf(outfile, "\tifeq ");
        writeLabel(fLabel);
        fprintf(outfile, "\n");
        writeExpr(expr->node.ternaryOp.middle);
        fprintf(outfile, "\tgoto ");
        writeLabel(tLabel);
        fprintf(outfile, "\n");
        writeLabel(fLabel);
        fprintf(outfile, ":\n");
        writeExpr(expr->node.ternaryOp.right);
        writeLabel(tLabel);
        fprintf(outfile, ":\n");
    }
}

void writeLiteral(ASTNode* lit) {
    char* str = lit->node.literal.value;
    if (lit->type.isArray) {
        if (lit->type.t == CHAR_TYPE_ID) {
            fprintf(outfile, "\tldc %s\n", str);
        }
    } else {
        if (lit->type.t == CHAR_TYPE_ID || lit->type.t == INT_TYPE_ID) {
            int val = lit->type.t == CHAR_TYPE_ID ? str[1] : atoi(str);
            if (val >= 0 && val <= 5) {
                fprintf(outfile, "\ticonst_%d\n", val);
            } else if (val >= -128 && val <= 127) {
                fprintf(outfile, "\tbipush %d\n", val);
            } else {
                fprintf(outfile, "\tldc %d\n", val);
            }
        } else if (lit->type.t == FLOAT_TYPE_ID) {
            float val = atof(str);
            fprintf(outfile, "\tldc %ff\n", val);
        }
    }
}

void writeVariable(ASTNode* var, int store) {
    int arr = var->nodeType == ARRAY_ACCESS;
    char* str = arr ? var->node.arrayAccess.array->node.var.name : var->node.var.name;
    int idx;
    typeInfo varType;
    if ((idx = checkVarTable(localTable, str)) >= 0) {
        varType = localTable->types[idx];
        char c = 'i';
        if (varType.isArray) {
            c = 'a';
        } else if (varType.t == FLOAT_TYPE_ID) {
            c = 'f';
        }
        char* loadstore = store && !arr ? "store" : "load";
        if (idx < 4) {
            fprintf(outfile, "\t%c%s_%d\n", c, loadstore, idx);
        } else {
            fprintf(outfile, "\t%c%s %d\n", c, loadstore, idx);
        }
    } else {
        idx = checkVarTable(program.variables, str);
        varType = program.variables->types[idx];
        char* getset = store && !arr ? "put" : "get";
        fprintf(outfile, "\t%sstatic Field %s %s %s\n", getset, filename, str, typeToJVM(varType));
    }
    if (arr) {
        writeExpr(var->node.arrayAccess.index);
        char c = 'i';
        if (varType.t == FLOAT_TYPE_ID) {
            c = 'f';
        }
        if (store) {
            fprintf(outfile, "\tdup2_x1\n\tpop2\n");
            fprintf(outfile, "\t%castore\n", c);
        } else {
            fprintf(outfile, "\t%caload\n", c);
        }
    }
}

void writeFunctionCall(ASTNode* call) {
    fproto proto = program.protos->protos[call->node.functionCall.protoId];
    for (int i = 0; i < call->node.functionCall.argCount; i++) {
        ASTNode* argExpr = call->node.functionCall.args[i];
        writeExpr(argExpr);
        if (argExpr->type.isArray && argExpr->type.t == CHAR_TYPE_ID) {
            fprintf(outfile, "\tinvokestatic Method lib440 java2c (Ljava/lang/String;)[C\n");
        }
    }
    char* name = proto.defined ? filename : "lib440";
    fprintf(outfile, "\tinvokestatic Method %s %s ", name, proto.name);
    writeSignature(proto);
    if (call->node.functionCall.protoId == 1) {
        fprintf(outfile, "\tpop\n");
    }
}

void writeAssignment(ASTNode* assign, int dup) {
    writeExpr(assign->node.assignment.value);
    if (dup) {
        fprintf(outfile, "\tdup\n");
    }
    writeVariable(assign->node.assignment.target, 1);
}

void writeUnaryOp(ASTNode* opNode) {
    char c = opNode->type.t == FLOAT_TYPE_ID ? 'f' : 'i';
    int op = opNode->node.unaryOp.op;
    ASTNode* expr = opNode->node.unaryOp.expr;
    writeExpr(expr);
    if (op == UNARY_MINUS_VAL) {
        fprintf(outfile, "\t%cneg\n", c);
    } else if (op == CHAR_CAST_VAL || op == INT_CAST_VAL) {
        if (expr->type.t == FLOAT_TYPE_ID) {
            fprintf(outfile, "\tf2i\n");
        }
    } else if (op == FLOAT_CAST_VAL) {
        if (expr->type.t == CHAR_TYPE_ID || expr->type.t == INT_TYPE_ID) {
            fprintf(outfile, "\ti2f\n");
        }
    }
}

void writeArrayAlloc(ASTNode* node) {
    char* str = node->node.varDecArray.name;
    int idx;
    typeInfo varType;
    writeExpr(node->node.varDecArray.length);
    if ((idx = checkVarTable(localTable, str)) >= 0) {
        varType = localTable->types[idx];
        char* t = "int";
        if (varType.t == CHAR_TYPE_ID) {
            t = "char";
        } else if (varType.t == FLOAT_TYPE_ID) {
            t = "float";
        }
        fprintf(outfile, "\tnewarray %s\n", t);
        if (idx < 4) {
            fprintf(outfile, "\tastore_%d\n", idx);
        } else {
            fprintf(outfile, "\tastore %d\n", idx);
        }
    } else {
        idx = checkVarTable(program.variables, str);
        varType = program.variables->types[idx];
        char* t = "int";
        if (varType.t == CHAR_TYPE_ID) {
            t = "char";
        } else if (varType.t == FLOAT_TYPE_ID) {
            t = "float";
        }
        fprintf(outfile, "\tnewarray %s\n", t);
        fprintf(outfile, "\tputstatic Field %s %s %s\n", filename, str, typeToJVM(varType));
    }
}

void writeBinOp(ASTNode* opNode) {
    char c = opNode->type.t == FLOAT_TYPE_ID ? 'f' : 'i';
    char* str;
    int cmp = 1;
    int op = opNode->node.binaryOp.op;
    writeExpr(opNode->node.binaryOp.left);
    writeExpr(opNode->node.binaryOp.right);
    if (op == '+') {
        str = "add";
        cmp = 0;
    } else if (op == '-') {
        str = "sub";
        cmp = 0;
    } else if (op == '*') {
        str = "mul";
        cmp = 0;
    } else if (op == '/') {
        str = "div";
        cmp = 0;
    } else if (op == '%') {
        str = "rem";
        cmp = 0;
    }
    if (cmp) {
        int tLabel = curLabel++;
        int fLabel = curLabel++;
        int rev = 1;
        if (op == EQ_EQ_VAL || op == NOT_EQ_VAL) {
            fprintf(outfile, "\tif_icmpeq ");
            if (op == NOT_EQ_VAL) {
                rev = 0;
            }
        } else if (op == '>' || op == LESS_EQ_VAL) {
            fprintf(outfile, "\tif_icmpgt ");
            if (op == LESS_EQ_VAL) {
                rev = 0;
            }
        } else if (op == '<' || op == GREATER_EQ_VAL) {
            fprintf(outfile, "\tif_icmplt ");
            if (op == GREATER_EQ_VAL) {
                rev = 0;
            }
        }
        writeLabel(tLabel);
        fprintf(outfile, "\n");
        if (rev) {
            fprintf(outfile, "\ticonst_0\n\tgoto ");
            writeLabel(fLabel);
            fprintf(outfile, "\n");
            writeLabel(tLabel);
            fprintf(outfile, ":\n\ticonst_1\n");
        } else {
            fprintf(outfile, "\ticonst_1\n\tgoto ");
            writeLabel(fLabel);
            fprintf(outfile, "\n");
            writeLabel(tLabel);
            fprintf(outfile, ":\n\ticonst_0\n");
        }
        writeLabel(fLabel);
        fprintf(outfile, ":\n");
    } else {
        fprintf(outfile, "\t%c%s\n", c, str);
    }
}

void writeLabel(int id) {
    char* ltext = calloc(4, 1);
    ltext[0] = 'L';
    sprintf(ltext + 1, "%d", id);
    fprintf(outfile, "%s", ltext);
    free(ltext);
}

void codeGenError(fproto f, char* description) {
    fprintf(stderr, "Code generation error in file %s.c at line %d\n%s %s\n", filename, f.defined, f.name, description);
    fclose(outfile);
    remove(outfilename);
    exit(1);
}
