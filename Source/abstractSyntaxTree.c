#include "abstractSyntaxTree.h"
#include <stdlib.h>
#include <stdio.h>

ASTNode* createNode(ASTNodeType type) {
    ASTNode* node = malloc(sizeof(ASTNode));
    node->nodeType = type;
    return node;
}

ASTNode* createLiteralNode(char* value) {
    ASTNode* node = createNode(LITERAL);
    node->node.literal.value = value;
    return node;
}

ASTNode* createVarNode(char* name) {
    ASTNode* node = createNode(VAR);
    node->node.var.name = name;
    return node;
}

ASTNode* createArrayAccessNode(ASTNode* array, ASTNode* index) {
    ASTNode* node = createNode(ARRAY_ACCESS);
    node->node.arrayAccess.array = array;
    node->node.arrayAccess.index = index;
    return node;
}

ASTNode* createMemberAccessNode(ASTNode* object, char* member) {
    ASTNode* node = createNode(MEMBER_ACCESS);
    node->node.memberAccess.object = object;
    node->node.memberAccess.member = member;
    return node;
}

ASTNode* createVarDecNode(char* type, int constant, ASTNode** decList, int count) {
    ASTNode* node = createNode(VAR_DEC);
    node->node.varDec.type = type;
    node->node.varDec.constant = constant;
    node->node.varDec.decList = decList;
    node->node.varDec.count = count;
    return node;
}

ASTNode* createVarDecArrayNode(char* name, ASTNode* length) {
    ASTNode* node = createNode(VAR_DEC_ARRAY);
    node->node.varDecArray.name = name;
    node->node.varDecArray.length = length;
    return node;
}

ASTNode* createStructDecNode(char* name, char** typeList, ASTNode** varList, int count) {
    ASTNode* node = createNode(STRUCT_DEC);
    node->node.structDec.name = name;
    node->node.structDec.typeList = typeList;
    node->node.structDec.varList = varList;
    node->node.structDec.count = count;
    return node;
}

ASTNode* createVarDecAssignNode(char* name, ASTNode* value) {
    ASTNode* node = createNode(VAR_DEC_ASSIGN);
    node->node.varDecAssign.name = name;
    node->node.varDecAssign.value = value;
    return node;
}

ASTNode* createAssignmentNode(ASTNode* target, ASTNode* value) {
    ASTNode* node = createNode(ASSIGNMENT);
    node->node.assignment.target = target;
    node->node.assignment.value = value;
    return node;
}

ASTNode* createUnaryOpNode(int op, ASTNode* expr) {
    ASTNode* node = createNode(UNARY_OP);
    node->node.unaryOp.op = op;
    node->node.unaryOp.expr = expr;
    return node;
}

ASTNode* createBinaryOpNode(int op, ASTNode* left, ASTNode* right) {
    ASTNode* node = createNode(BINARY_OP);
    node->node.binaryOp.op = op;
    node->node.binaryOp.left = left;
    node->node.binaryOp.right = right;
    return node;
}

ASTNode* createTernaryOpNode(ASTNode* left, ASTNode* middle, ASTNode* right) {
    ASTNode* node = createNode(TERNARY_OP);
    node->node.ternaryOp.left = left;
    node->node.ternaryOp.middle = middle;
    node->node.ternaryOp.right = right;
    return node;
}

ASTNode* createFunctionDecNode(char* name, char* returnType, ASTNode** params, int paramCount) {
    ASTNode* node = createNode(FUNCTION_DEC);
    node->node.functionDec.name = name;
    node->node.functionDec.returnType = returnType;
    node->node.functionDec.params = params;
    node->node.functionDec.paramCount = paramCount;
    return node;
}

ASTNode* createFunctionDefNode(ASTNode* functionDec, ASTNode* body) {
    ASTNode* node = createNode(FUNCTION_DEF);
    node->node.functionDef.functionDec = functionDec;
    node->node.functionDef.body = body;
    return node;
}

ASTNode* createFunctionCallNode(char* name, ASTNode** args, int argCount) {
    ASTNode* node = createNode(FUNCTION_CALL);
    node->node.functionCall.name = name;
    node->node.functionCall.args = args;
    node->node.functionCall.argCount = argCount;
    return node;
}

ASTNode* createStatementBlockNode(ASTNode** statements, int count) {
    ASTNode* node = createNode(STATEMENT_BLOCK);
    node->node.statementBlock.statements = statements;
    node->node.statementBlock.count = count;
    return node;
}

ASTNode* createIfNode(ASTNode* condition, ASTNode* body) {
    ASTNode* node = createNode(IF);
    node->node.ifStatement.condition = condition;
    node->node.ifStatement.body = body;
    return node;
}

ASTNode* createIfElseNode(ASTNode* condition, ASTNode* ifBody, ASTNode* elseBody) {
    ASTNode* node = createNode(IF_ELSE);
    node->node.ifElseStatement.condition = condition;
    node->node.ifElseStatement.ifBody = ifBody;
    node->node.ifElseStatement.elseBody = elseBody;
    return node;
}

ASTNode* createForLoopNode(ASTNode* expr1, ASTNode* expr2, ASTNode* expr3, ASTNode* body) {
    ASTNode* node = createNode(FOR);
    node->node.forLoop.expr1 = expr1;
    node->node.forLoop.expr2 = expr2;
    node->node.forLoop.expr3 = expr3;
    node->node.forLoop.body = body;
    return node;
}

ASTNode* createWhileLoopNode(ASTNode* condition, ASTNode* body) {
    ASTNode* node = createNode(WHILE);
    node->node.whileLoop.condition = condition;
    node->node.whileLoop.body = body;
    return node;
}

ASTNode* createDoWhileLoopNode(ASTNode* condition, ASTNode* body) {
    ASTNode* node = createNode(DO_WHILE);
    node->node.doWhileLoop.condition = condition;
    node->node.doWhileLoop.body = body;
    return node;
}

ASTNode* createControlFlowNode(int type) {
    ASTNode* node = createNode(CONTROL_FLOW);
    node->node.controlFlow.type = type;
    return node;
}

ASTNode* createReturnNode(ASTNode* value) {
    ASTNode* node = createNode(RETURN);
    node->node.returnStatement.value = value;
    return node;
}

ASTNode* createProgramNode(ASTNode** nodes, int count) {
    ASTNode* node = createNode(ROOT);
    node->node.program.nodes = nodes;
    node->node.program.count = count;
    return node;
}

void deleteNode(ASTNode* node) {
    if (!node) {
        return;
    }
    switch (node->nodeType) {
        case LITERAL:
            free(node->node.literal.value);
            break;
        case VAR:
            free(node->node.var.name);
            break;
        case ARRAY_ACCESS:
            deleteNode(node->node.arrayAccess.array);
            deleteNode(node->node.arrayAccess.index);
            break;
        case MEMBER_ACCESS:
            deleteNode(node->node.memberAccess.object);
            free(node->node.memberAccess.member);
            break;
        case VAR_DEC:
            for (int i = 0; i < node->node.varDec.count; i++) {
                deleteNode(node->node.varDec.decList[i]);
            }
            free(node->node.varDec.decList);
            free(node->node.varDec.type);
            break;
        case VAR_DEC_ARRAY:
            free(node->node.varDecArray.name);
            deleteNode(node->node.varDecArray.length);
            break;
        case STRUCT_DEC:
            for (int i = 0; i < node->node.structDec.count; i++) {
                deleteNode(node->node.structDec.varList[i]);
                free(node->node.structDec.typeList[i]);
            }
            free(node->node.structDec.name);
            free(node->node.structDec.typeList);
            free(node->node.structDec.varList);
            break;
        case VAR_DEC_ASSIGN:
            deleteNode(node->node.varDecAssign.value);
            free(node->node.varDecAssign.name);
            break;
        case ASSIGNMENT:
            deleteNode(node->node.assignment.target);
            deleteNode(node->node.assignment.value);
            break;
        case UNARY_OP:
            deleteNode(node->node.unaryOp.expr);
            break;
        case BINARY_OP:
            deleteNode(node->node.binaryOp.left);
            deleteNode(node->node.binaryOp.right);
            break;
        case TERNARY_OP:
            deleteNode(node->node.ternaryOp.left);
            deleteNode(node->node.ternaryOp.middle);
            deleteNode(node->node.ternaryOp.right);
            break;
        case FUNCTION_DEC:
            free(node->node.functionDec.name);
            free(node->node.functionDec.returnType);
            for (int i = 0; i < node->node.functionDec.paramCount; i++) {
                deleteNode(node->node.functionDec.params[i]);
            }
            free(node->node.functionDec.params);
            break;
        case FUNCTION_DEF:
            deleteNode(node->node.functionDef.functionDec);
            deleteNode(node->node.functionDef.body);
            break;
        case FUNCTION_CALL:
            free(node->node.functionCall.name);
            for (int i = 0; i < node->node.functionCall.argCount; i++) {
                deleteNode(node->node.functionCall.args[i]);
            }
            free(node->node.functionCall.args);
            break;
        case STATEMENT_BLOCK:
            for (int i = 0; i < node->node.statementBlock.count; i++) {
                deleteNode(node->node.statementBlock.statements[i]);
            }
            free(node->node.statementBlock.statements);
            break;
        case IF:
            deleteNode(node->node.ifStatement.condition);
            deleteNode(node->node.ifStatement.body);
            break;
        case IF_ELSE:
            deleteNode(node->node.ifElseStatement.condition);
            deleteNode(node->node.ifElseStatement.ifBody);
            deleteNode(node->node.ifElseStatement.elseBody);
            break;
        case FOR:
            deleteNode(node->node.forLoop.expr1);
            deleteNode(node->node.forLoop.expr2);
            deleteNode(node->node.forLoop.expr3);
            deleteNode(node->node.forLoop.body);
            break;
        case WHILE:
            deleteNode(node->node.whileLoop.condition);
            deleteNode(node->node.whileLoop.body);
            break;
        case DO_WHILE:
            deleteNode(node->node.doWhileLoop.condition);
            deleteNode(node->node.doWhileLoop.body);
            break;
        case CONTROL_FLOW:
            break;
        case RETURN:
            deleteNode(node->node.returnStatement.value);
            break;
        case ROOT:
            for (int i = 0; i < node->node.program.count; i++) {
                deleteNode(node->node.program.nodes[i]);
            }
            free(node->node.program.nodes);
            break;
    }
    free(node);
}

void printAST(ASTNode* node, int depth) {
    if (!node) {
        return;
    }
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    switch (node->nodeType) {
        case LITERAL:
            printf("Literal: %s\n", node->node.literal.value);
            break;
        case VAR:
            printf("Var: %s\n", node->node.var.name);
            break;
        case ARRAY_ACCESS:
            printf("Array Access\n");
            printAST(node->node.arrayAccess.array, depth + 1);
            printAST(node->node.arrayAccess.index, depth + 1);
            break;
        case MEMBER_ACCESS:
            printf("Member Access: %s\n", node->node.memberAccess.member);
            printAST(node->node.memberAccess.object, depth + 1);
            break;
        case VAR_DEC:
            printf("Var Dec: %s\n", node->node.varDec.type);
            for (int i = 0; i < node->node.varDec.count; i++) {
                printAST(node->node.varDec.decList[i], depth + 1);
            }
            break;
        case VAR_DEC_ARRAY:
            printf("Array: %s\n", node->node.varDecArray.name);
            printAST(node->node.varDecArray.length, depth + 1);
            break;
        case VAR_DEC_ASSIGN:
            printf("Var Dec Assign: %s\n", node->node.varDecAssign.name);
            printAST(node->node.varDecAssign.value, depth + 1);
            break;
        case ASSIGNMENT:
            printf("Assignment\n");
            printAST(node->node.assignment.target, depth + 1);
            printAST(node->node.assignment.value, depth + 1);
            break;
        case UNARY_OP:
            printf("Unary Op: %d\n", node->node.unaryOp.op);
            printAST(node->node.unaryOp.expr, depth + 1);
            break;
        case BINARY_OP:
            printf("Binary Op: %d\n", node->node.binaryOp.op);
            printAST(node->node.binaryOp.left, depth + 1);
            printAST(node->node.binaryOp.right, depth + 1);
            break;
        case TERNARY_OP:
            printf("Ternary Op\n");
            printAST(node->node.ternaryOp.left, depth + 1);
            printAST(node->node.ternaryOp.middle, depth + 1);
            printAST(node->node.ternaryOp.right, depth + 1);
            break;
        case FUNCTION_DEC:
            printf("Function Dec: %s\n", node->node.functionDec.name);
            for (int i = 0; i < node->node.functionDec.paramCount; i++) {
                printAST(node->node.functionDec.params[i], depth + 1);
            }
            break;
        case FUNCTION_DEF:
            printf("Function Def:\n");
            printAST(node->node.functionDef.functionDec, depth + 1);
            printAST(node->node.functionDef.body, depth + 1);
            break;
        case FUNCTION_CALL:
            printf("Function Call: %s()\n", node->node.functionCall.name);
            for (int i = 0; i < node->node.functionCall.argCount; i++) {
                printAST(node->node.functionCall.args[i], depth + 1);
            }
            break;
        case STATEMENT_BLOCK:
            printf("Statement Block\n");
            for (int i = 0; i < node->node.statementBlock.count; i++) {
                printAST(node->node.statementBlock.statements[i], depth + 1);
            }
            break;
        case IF:
            printf("If\n");
            printAST(node->node.ifStatement.condition, depth + 1);
            printAST(node->node.ifStatement.body, depth + 1);
            break;
        case IF_ELSE:
            printf("If Else\n");
            printAST(node->node.ifElseStatement.condition, depth + 1);
            printAST(node->node.ifElseStatement.ifBody, depth + 1);
            printAST(node->node.ifElseStatement.elseBody, depth + 1);
            break;
        case FOR:
            printf("For\n");
            printAST(node->node.forLoop.expr1, depth + 1);
            printAST(node->node.forLoop.expr2, depth + 1);
            printAST(node->node.forLoop.expr3, depth + 1);
            printAST(node->node.forLoop.body, depth + 1);
            break;
        case WHILE:
            printf("While\n");
            printAST(node->node.whileLoop.condition, depth + 1);
            printAST(node->node.whileLoop.body, depth + 1);
            break;
        case DO_WHILE:
            printf("Do While\n");
            printAST(node->node.doWhileLoop.body, depth + 1);
            printAST(node->node.doWhileLoop.condition, depth + 1);
            break;
        case CONTROL_FLOW:
            printf("Control Flow: %d\n", node->node.controlFlow.type);
            break;
        case RETURN:
            printf("Return\n");
            printAST(node->node.returnStatement.value, depth + 1);
            break;
        case ROOT:
            for (int i = 0; i < node->node.program.count; i++) {
                printAST(node->node.program.nodes[i], depth);
            }
            break;
        default:
            break;
    }
}
