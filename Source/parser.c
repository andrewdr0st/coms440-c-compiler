#include "parser.h"
#include "lexer.h"
#include "abstractSyntaxTree.h"
#include "astStack.h"
#include "operators.h"
#include "types.h"
#include "varTable.h"
#include "codeGen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typeList* tList;
varTable* globalVarTable;
varTable* localVarTable;
protoTable* functionProtos;
structDefTable* structDefs;
int currentFunc = 0;
int inLoop = 0;

programInfo parse(lexer* l) {
    tList = createTypeList();
    globalVarTable = createVarTable();
    localVarTable = createVarTable();
    functionProtos = createProtoTable();
    structDefs = createStructDefTable();
    astStack* stack = createAstStack();
    createLibProtos(functionProtos);
    int count = 0;
    nextToken(l);
    while (!l->finished) {
        pushAstStack(stack, parseFunction(l));
        count++;
    }
    ASTNode* ast = createProgramNode(convertAstStackToArray(stack), count);
    programInfo prog = {ast, globalVarTable, functionProtos};
    return prog;
}

ASTNode* parseFunction(lexer* l) {
    ASTNode* node = NULL;
    astStack* stack;

    typeInfo ti = parseType(l);
    if (ti.t > 3) {
        if (l->current.value == '{') {
            typeStack* tStack = createTypeStack();
            strStack* identStack = createStrStack();
            nextToken(l);
            int count = 0;
            while(l->current.value != '}') {
                typeInfo t = parseType(l);
                if (t.t > 3) {
                    if (t.t - 4 >= structDefs->size) {
                        typeError(l, "Unkown type struct", tList->names[t.t]);
                    }
                }
                if (l->current.value != IDEN_VAL) {
                    parserError(l, "Expected an identifier");
                }
                while (l->current.value != ';') {
                    if (l->current.value != IDEN_VAL) {
                        parserError(l, "Expected an identifier");
                    }
                    char* i = copyLexeme(l);
                    pushStrStack(identStack, i);
                    nextToken(l);
                    if (l->current.value == '[') {
                        nextToken(l);
                        if (l->current.value != INT_LIT_VAL) {
                            parserError(l, "Expected an integer literal");
                        }
                        nextToken(l);
                        checkAndConsumeChar(l, ']');
                        t.isArray = 1;
                    }
                    pushTypeStack(tStack, t);
                    count++;
                    if (l->current.value == ';') {
                        break;
                    }
                    checkAndConsumeChar(l, ',');
                }
                checkAndConsumeChar(l, ';');
            }
            nextToken(l);
            checkAndConsumeChar(l, ';');
            createStructDef(structDefs, ti.t, convertTypeStackToList(tStack), convertStrStackToList(identStack), count);
            return NULL;
        }
    }
    if (l->current.value != IDEN_VAL) {
        parserError(l, "Expected an identifier");
    }
    char* ident = copyLexeme(l);
    nextToken(l);

    if (l->current.value == '(') {
        int existingFun = checkProtoTable(functionProtos, ident);
        if (existingFun >= 0 && !typecmp(functionProtos->protos[existingFun].returnType, ti)) {
            typeError(l, "Redeclaration of function", ident);
        } else if (checkVarTable(globalVarTable, ident) >= 0) {
            typeError(l, "Redeclaration of variable", ident);
        }
        typeStack* tstack = createTypeStack();
        int count = 0;
        nextToken(l);
        while (l->current.value != ')') {
            typeInfo t = parseType(l);
            if (l->current.value != IDEN_VAL) {
                parserError(l, "Expected an identifier");
            } else if (t.t == VOID_TYPE_ID) {
                typeError(l, "Paramter cannot have type", "void");
            }
            char* i = copyLexeme(l);
            nextToken(l);
            if (l->current.value == '[') {
                nextToken(l);
                checkAndConsumeChar(l, ']');
                t.isArray = 1;
            }
            if (checkVarTable(localVarTable, i) >= 0) {
                typeError(l, "Redeclaration of parameter", i);
            }
            addToVarTable(localVarTable, i, t);
            pushTypeStack(tstack, t);
            if (existingFun >= 0) {
                fproto f = functionProtos->protos[existingFun];
                if (count >= f.paramCount) {
                    typeError(l, "Too many parameters in function declaration", ident);
                } else if (!typecmp(f.paramTypes[count], t)) {
                    typeError(l, "Parameter type mismatch in function declaration", ident);
                }
            }
            count++;
            if (l->current.value == ')') {
                break;
            }
            checkAndConsumeChar(l, ',');
            if (!checkType(l)) {
                parserError(l, "Expected type name");
            }
        }
        nextToken(l);
        if (existingFun < 0) {
            existingFun = createProto(functionProtos, ident, ti, convertTypeStackToList(tstack), count);
        } else if (functionProtos->protos[existingFun].paramCount != count) {
            typeError(l, "Parameter count mismatch in function declaration", ident);
        }
        if (l->current.value == '{') {
            if (functionProtos->protos[existingFun].defined) {
                typeError(l, "Redefinition of function", ident);
            }
            currentFunc = existingFun;
            nextToken(l);
            int count = 0;
            stack = createAstStack();
            while (l->current.value != '}') {
                if (checkType(l)) {
                    typeInfo t = parseType(l);
                    if (l->current.value != IDEN_VAL) {
                        parserError(l, "Expected an identifier");
                    }
                    char* v = copyLexeme(l);
                    nextToken(l);
                    pushAstStack(stack, parseVarDec(l, t, v, 1));
                } else {
                    pushAstStack(stack, parseStatement(l));
                }
                count++;
            }
            checkAndConsumeChar(l, '}');
            ASTNode* body = createStatementBlockNode(convertAstStackToArray(stack), count);
            node = createFunctionDefNode(existingFun, body);
            functionProtos->protos[existingFun].defined = l->lineno;
            functionProtos->protos[existingFun].locals = localVarTable;
            localVarTable = createVarTable();
        } else {
            checkAndConsumeChar(l, ';');
            clearVarTable(localVarTable);
        }
    } else {
        node = parseVarDec(l, ti, ident, 0);
    }

    return node;
}

ASTNode* parseVarDec(lexer* l, typeInfo tInfo, char* ident, int depth) {
    ASTNode* node;
    astStack* stack = createAstStack();
    if (tInfo.t == VOID_TYPE_ID) {
        typeError(l, "Variable cannot have type", "void");
    }
    if (tInfo.t > 3) {
        if (tInfo.t - 4 >= structDefs->size) {
            typeError(l, "Unkown type struct", tList->names[tInfo.t]);
        }
    }
    stack = createAstStack();
    int count = 0;
    while(1) {
        if (l->current.value == '[') {
            nextToken(l);
            if (l->current.value != INT_LIT_VAL) {
                parserError(l, "Expected an integer literal");
            }
            ASTNode* arrLen = createLiteralNode(copyLexeme(l), createTypeInfo(INT_TYPE_ID, 0, 1));
            nextToken(l);
            checkAndConsumeChar(l, ']');
            pushAstStack(stack, createVarDecArrayNode(ident, arrLen));
            tInfo.isArray = 1;
        } else if (l->current.value == '=') {
            nextToken(l);
            ASTNode* val = parseExpression(l);
            typeInfo ti = tInfo;
            if (!typecmp(tInfo, val->type)) {
                ti = widen(tInfo, val->type);
                if (ti.t == 0 || tInfo.t < val->type.t) {
                    typeError(l, "Invalid input type for assignment, expected", tList->names[tInfo.t]);
                }
            }
            pushAstStack(stack, createAssignmentNode(createVarNode(ident, tInfo), val, tInfo));
        } else {
            pushAstStack(stack, createVarNode(ident, tInfo));
        }
        if (depth == 1) {
            if (checkVarTable(localVarTable, ident) >= 0) {
                typeError(l, "Redefinition of local variable", ident);
            } else {
                addToVarTable(localVarTable, ident, tInfo);
            }
        } else if (checkVarTable(globalVarTable, ident) >= 0) {
            typeError(l, "Redefinition of global variable", ident);
        } else {
            addToVarTable(globalVarTable, ident, tInfo);
        }
        count++;
        if (l->current.value == ';') {
            nextToken(l);
            break;
        }
        checkAndConsumeChar(l, ',');
        if (l->current.value != IDEN_VAL) {
            parserError(l, "Expected an identifier");
        }
        ident = copyLexeme(l);
        nextToken(l);
    }
    node = createVarDecNode(convertAstStackToArray(stack), count);

    return node;
}

ASTNode* parseStatement(lexer* l) {
    ASTNode* node;
    ASTNode* exprNode = NULL;
    ASTNode* sBlockNode = NULL;

    if (l->current.value == ';') {
        nextToken(l);
        node = NULL;
    } else if (l->current.value == CONTINUE_VAL || l->current.value == BREAK_VAL) {
        if (!inLoop) {
            parserError(l, "Control flow statement found outside of loop");
        }
        node = createControlFlowNode(l->current.value);
        nextToken(l);
        checkAndConsumeChar(l, ';');
    } else if (l->current.value == RETURN_VAL) {
        typeInfo returnType = {0, 0, 0};
        typeInfo fType = functionProtos->protos[currentFunc].returnType;
        nextToken(l);
        if (l->current.value != ';') {
            exprNode = parseExpression(l);
            returnType = exprNode->type;
        }
        if (!typecmp(fType, returnType)) {
            typeInfo w = widen(fType, returnType);
            if (w.t == 0 || fType.t < returnType.t) {
                typeError(l, "Return statement does not have type", tList->names[fType.t]);
            }
        }
        node = createReturnNode(exprNode, returnType);
        checkAndConsumeChar(l, ';');
    } else if (l->current.value == IF_VAL) {
        nextToken(l);
        checkAndConsumeChar(l, '(');
        exprNode = parseExpression(l);
        if (exprNode->type.t < 1 || exprNode->type.t > 3 || exprNode->type.isArray) {
            typeError(l, "Conditional expression must be a", "numerical type");
        }
        checkAndConsumeChar(l, ')');
        sBlockNode = parseStatementBlock(l);
        if (l->current.value == ELSE_VAL) {
            nextToken(l);
            ASTNode* elseBody = parseStatementBlock(l);
            node = createIfElseNode(exprNode, sBlockNode, elseBody);
        } else {
            node = createIfNode(exprNode, sBlockNode);
        }
    } else if (l->current.value == FOR_VAL) {
        ASTNode* exprNode2 = NULL;
        ASTNode* exprNode3 = NULL;
        nextToken(l);
        checkAndConsumeChar(l, '(');
        if (l->current.value != ';') {
            exprNode = parseExpression(l);
        }
        checkAndConsumeChar(l, ';');
        if (l->current.value != ';') {
            exprNode2 = parseExpression(l);
            if (exprNode2->type.t < 1 || exprNode2->type.t > 3 || exprNode->type.isArray) {
                typeError(l, "Conditional expression must be a", "numerical type");
            }
        }
        checkAndConsumeChar(l, ';');
        if (l->current.value != ')') {
            exprNode3 = parseExpression(l);
        }
        checkAndConsumeChar(l, ')');
        inLoop++;
        sBlockNode = parseStatementBlock(l);
        inLoop--;
        node = createForLoopNode(exprNode, exprNode2, exprNode3, sBlockNode);
    } else if (l->current.value == WHILE_VAL) {
        nextToken(l);
        checkAndConsumeChar(l, '(');
        exprNode = parseExpression(l);
        if (exprNode->type.t < 1 || exprNode->type.t > 3 || exprNode->type.isArray) {
            typeError(l, "Conditional expression must be a", "numerical type");
        }
        checkAndConsumeChar(l, ')');
        inLoop++;
        sBlockNode = parseStatementBlock(l);
        inLoop--;
        node = createWhileLoopNode(exprNode, sBlockNode);
    } else if (l->current.value == DO_VAL) {
        nextToken(l);
        inLoop++;
        sBlockNode = parseStatementBlock(l);
        inLoop--;
        if (l->current.value != WHILE_VAL) {
            parserError(l, "Expected keyword while");
        }
        nextToken(l);
        checkAndConsumeChar(l, '(');
        exprNode = parseExpression(l);
        if (exprNode->type.t < 1 || exprNode->type.t > 3 || exprNode->type.isArray) {
            typeError(l, "Conditional expression must be a", "numerical type");
        }
        checkAndConsumeChar(l, ')');
        node = createDoWhileLoopNode(exprNode, sBlockNode);
    } else {
        node = parseExpression(l);
        checkAndConsumeChar(l, ';');
    }

    return node;
}

ASTNode* parseStatementBlock(lexer* l) {
    ASTNode** statements = NULL;
    int count = 0;
    astStack* stack = createAstStack();
    if (l->current.value == '{') {
        nextToken(l);
        while (l->current.value != '}') {
            pushAstStack(stack, parseStatement(l));
            count++;
            if (l->finished) {
                parserError(l, "Expected }");
            }
        }
        nextToken(l);
    } else {
        pushAstStack(stack, parseStatement(l));
        count++;
    }

    statements = convertAstStackToArray(stack);
    return createStatementBlockNode(statements, count);
}

ASTNode* parseIdentifier(lexer* l, int inStruct) {
    ASTNode* node;
    ASTNode* idx;
    typeInfo ti;
    int identType = 0;
    int tidx = 0;
    char* ident = copyLexeme(l);
    if (inStruct) {
        ti = checkStructMemberType(structDefs, inStruct, ident);
        if (ti.t == 0) {
            typeError(l, "struct has no member", ident);
        }
    } else if ((tidx = checkVarTable(localVarTable, ident)) >= 0) {
        ti = localVarTable->types[tidx];
    } else if ((tidx = checkVarTable(globalVarTable, ident)) >= 0) {
        ti = globalVarTable->types[tidx];
    } else if ((tidx = checkProtoTable(functionProtos, ident)) >= 0) {
        ti = functionProtos->protos[tidx].returnType;
        identType = 1;
    } else {
        typeError(l, "Unkown identifier", ident);
    }
    nextToken(l);
    int arrAccess = 0;

    if (l->current.value == '[') {
        if (!ti.isArray) {
            typeError(l, ident, "is not an array");
        }
        nextToken(l);
        idx = parseExpression(l);
        typeInfo idxt = idx->type;
        if (idxt.isArray || !(idxt.t == CHAR_TYPE_ID || idxt.t == INT_TYPE_ID)) {
            typeError(l, "Can only index into array", "with type int");
        }
        if (l->current.value != ']') {
            parserError(l, "Missing closing ]");
        }
        nextToken(l);
        arrAccess = 1;
    } else if (l->current.value == '(') {
        if (identType != 1) {
            typeError(l, ident, "is not a function");
        }
        nextToken(l);
        ASTNode** args = NULL;
        int argCount = 0;
        astStack* aStack = createAstStack();
        int fval = l->current.value;
        fproto fp = functionProtos->protos[tidx];
        while(fval != ')') {
            ASTNode* argNode = parseExpression(l);
            if (argCount >= fp.paramCount) {
                typeError(l, "Incorrect number of arguments for function", ident);
            }
            if (!typecmp(fp.paramTypes[argCount], argNode->type)) {
                typeInfo w = widen(fp.paramTypes[argCount], argNode->type);
                if (w.t == 0 || fp.paramTypes[argCount].t < argNode->type.t) {
                    typeError(l, "Incorrect type for argument of", ident);
                }
            }
            argCount++;
            pushAstStack(aStack, argNode);
            if (l->current.value == ')') {
                break;
            }
            if (l->current.value != ',') {
                parserError(l, "Expected ,");
            }
            nextToken(l);
        }
        nextToken(l);
        if (aStack->current > -1) {
            argCount = aStack->current + 1;
            args = convertAstStackToArray(aStack);
        }
        if (argCount != fp.paramCount) {
            typeError(l, "Incorrect number of arguments for function", ident);
        }
        node = createFunctionCallNode(tidx, args, argCount, ti);
        return node;
    }

    if (l->current.value == '.') {
        if (ti.t < 4) {
            typeError(l, ident, "is not a struct");
        }
        nextToken(l);
        if (l->current.value != IDEN_VAL) {
            parserError(l, "Expected an identifier");
        }
        ASTNode* n = parseIdentifier(l, ti.t);
        typeInfo t = n->type;
        if (ti.isConst) {
            t.isConst = 1;
        }
        node = createMemberAccessNode(n, ident, t);
    } else {
        node = createVarNode(ident, ti);
    }

    if (arrAccess) {
        ASTNode* tmp = node;
        ti.isArray = 0;
        node = createArrayAccessNode(tmp, idx, ti);
    }

    return node;
}

ASTNode* parseExpression(lexer* l) {
    astStack* aStack = createAstStack();
    opStack* oStack = createOpStack();
    ASTNode* tmp;
    int parens = 0;
    int qmarks = 0;
    int backtrack = 0;
    int foundEnd = 0;
    int wasOp = 1;

    while(1) {
        if (foundEnd && oStack->current == -1) {
            break;
        }

        if (backtrack || foundEnd) {
            if (peekOpStack(oStack).op == '(') {
                popOpStack(oStack);
                parens--;
                backtrack = 0;
            } else {
                processOpStack(l, oStack, aStack);
            }
            continue;
        }

        if (l->current.value == CHAR_LIT_VAL || l->current.value == INT_LIT_VAL || l->current.value == REAL_LIT_VAL || l->current.value == STR_LIT_VAL || l->current.value == HEX_VAL) {
            if (!wasOp) {
                parserError(l, "Expected operator");
            }
            char* val = copyLexeme(l);
            typeInfo t;
            if (l->current.value == CHAR_LIT_VAL) {
                t = createTypeInfo(CHAR_TYPE_ID, 0, 0);
            } else if (l->current.value == INT_LIT_VAL || l->current.value == HEX_VAL) {
                t = createTypeInfo(INT_TYPE_ID, 0, 0);
            } else if (l->current.value == REAL_LIT_VAL) {
                t = createTypeInfo(FLOAT_TYPE_ID, 0, 0);
            } else {
                t = createTypeInfo(CHAR_TYPE_ID, 1, 1);
            }
            tmp = createLiteralNode(val, t);
            pushAstStack(aStack, tmp);
            nextToken(l);
            wasOp = 0;
        } else if (l->current.value == IDEN_VAL) {
            if (!wasOp) {
                parserError(l, "Expected operator");
            }
            tmp = parseIdentifier(l, 0);
            pushAstStack(aStack, tmp);
            wasOp = 0;
        } else if (l->current.value == '(') {
            nextToken(l);
            if (checkType(l)) {
                typeInfo t = parseType(l);
                int tOp = 0;
                if (t.t == CHAR_TYPE_ID) {
                    tOp = CHAR_CAST_VAL;
                } else if (t.t == INT_TYPE_ID) {
                    tOp = INT_CAST_VAL;
                } else if (t.t == FLOAT_TYPE_ID) {
                    tOp = FLOAT_CAST_VAL;
                } else {
                    typeError(l, "invalid", "cast");
                }
                pushOpStack(oStack, getOp(tOp));
                checkAndConsumeChar(l, ')');
            } else {
                parens++;
                pushOpStack(oStack, getOp('('));
            }
            wasOp = 1;
        } else if (l->current.value == ')') {
            if (parens == 0) {
                foundEnd = 1;
            } else {
                nextToken(l);
                backtrack = 1;
                wasOp = 0;
            }
        } else {
            int opIdx = searchOpTable(l->current.value);
            if (opIdx < 0) {
                foundEnd = 1;
            } else {
                operatorEntry curOp = getOp(l->current.value);
                if (curOp.op == '-' && wasOp) {
                    curOp = getOp(UNARY_MINUS_VAL);
                }
                if (wasOp && curOp.priority != 12) {
                    parserError(l, "Expected identifier or literal");
                }
                if (curOp.op == '?') {
                    qmarks++;
                } else if (curOp.op == ':') {
                    qmarks--;
                    if (qmarks < 0) {
                        parserError(l, ": does not have a matching ?");
                    }
                } else if (curOp.priority == 1) {
                    tmp = peekAstStack(aStack);
                    if (tmp->nodeType != VAR && tmp->nodeType != MEMBER_ACCESS && tmp->nodeType != ARRAY_ACCESS) {
                        parserError(l, "Assignment can only be done to an l-value");
                    } else if (tmp->type.isConst) {
                        typeError(l, "Cannot assign to const", "variable");
                    }
                }
                operatorEntry topOp = peekOpStack(oStack);
                if ((curOp.priority > topOp.priority) || ((curOp.priority == topOp.priority) && curOp.rightAssociative)) {
                    pushOpStack(oStack, curOp);
                    nextToken(l);
                    if (curOp.op != PLUS_PLUS_VAL && curOp.op != MINUS_MINUS_VAL) {
                        wasOp = 1;
                    }
                } else {
                    processOpStack(l, oStack, aStack);
                }
            }
        }
    }

    if (aStack->current != 0) {
        parserError(l, "Invalid expression");
    } else if (parens != 0) {
        parserError(l, "Unmatched (");
    }
    tmp = popAstStack(aStack);
    deleteOpStack(oStack);
    destroyAstStack(aStack);
    return tmp;
}

void processOpStack(lexer* l, opStack* oStack, astStack* aStack) {
    operatorEntry opE = popOpStack(oStack);
    typeInfo ti = {0, 0, 0};
    if (opE.operands == 1) {
        if (aStack->current < 0) {
            parserError(l, "Invalid expression");
        }
        ASTNode* n1 = popAstStack(aStack);
        if (!checkInputType(opE.inType, n1->type)) {
            typeError(l, "Invalid input type for", "expression");
        }
        if (opE.outType > 0) {
            ti.t = opE.outType;
        } else {
            ti.t = n1->type.t;
        }
        pushAstStack(aStack, createUnaryOpNode(opE.op, n1, ti));
    } else if (opE.operands == 2) {
        if (aStack->current < 1) {
            parserError(l, "Invalid expression");
        }
        ASTNode* n2 = popAstStack(aStack);
        ASTNode* n1 = popAstStack(aStack);
        if (!checkInputType(opE.inType, n1->type) || !checkInputType(opE.inType, n2->type)) {
            typeError(l, "Invalid input type for", "expression");
        }
        ti = widen(n1->type, n2->type);
        if (opE.outType > 0) {
            ti.t = opE.outType;
        }
        pushAstStack(aStack, createBinaryOpNode(opE.op, n1, n2, ti));
    } else if (opE.operands == 3) {
        if (aStack->current < 2) {
            parserError(l, "Invalid expression");
        }
        if (opE.op == '?' || popOpStack(oStack).op != '?') {
            parserError(l, "? does not have matching :");
        }
        ASTNode* n3 = popAstStack(aStack);
        ASTNode* n2 = popAstStack(aStack);
        ASTNode* n1 = popAstStack(aStack);
        if (!checkInputType(NUMERIC_TYPE_ID, n1->type)) {
            typeError(l, "Invalid input type for", "expression");
        }
        ti = widen(n2->type, n3->type);
        if (ti.t == 0) {
            if (typecmp(n2->type, n3->type)) {
                ti = n2->type;
            } else {
                typeError(l, "Invalid input type for", "expression");
            }
        }
        pushAstStack(aStack, createTernaryOpNode(n1, n2, n3, ti));
    } else {
        if (aStack->current < 1) {
            parserError(l, "Invalid expression");
        }
        ASTNode* n2 = popAstStack(aStack);
        ASTNode* n1 = popAstStack(aStack);
        if (!typecmp(n1->type, n2->type)) {
            ti = widen(n1->type, n2->type);
            if (ti.t == 0 || n1->type.t < n2->type.t) {
                typeError(l, "Invalid input type for assignment, expected", tList->names[n1->type.t]);
            }
        }
        if (opE.op == PLUS_EQ_VAL) {
            n2 = createBinaryOpNode('+', n1, n2, ti);
        } else if (opE.op == MINUS_EQ_VAL) {
            n2 = createBinaryOpNode('-', n1, n2, ti);
        } else if (opE.op == MULT_EQ_VAL) {
            n2 = createBinaryOpNode('*', n1, n2, ti);
        } else if (opE.op == DIV_EQ_VAL) {
            n2 = createBinaryOpNode('/', n1, n2, ti);
        }
        pushAstStack(aStack, createAssignmentNode(n1, n2, n1->type));
    }
}

int checkType(lexer* l) {
    int val = l->current.value;
    return (val == CONST_VAL || val == STRUCT_VAL || val == TYPE_VAL); 
}

typeInfo parseType(lexer*l) {
    if (!checkType(l)) {
        parserError(l, "Expected type name");
    }
    char* typeName = NULL;
    int i = 0;
    int foundType = 0;
    int foundConst = 0;
    int foundStruct = 0;
    while (i < 2) {
        if (l->current.value == TYPE_VAL && !foundType) {
            foundType = 1;
            typeName = copyLexeme(l);
        } else if (l->current.value == CONST_VAL && !foundConst) {
            foundConst = 1;
        } else if (l->current.value == STRUCT_VAL && !foundStruct) {
            foundStruct = 1;
        } else if (l->current.value == IDEN_VAL && foundStruct && !foundType) {
            foundType = 1;
            typeName = copyLexeme(l);
        } else {
            break;
        }
        nextToken(l);
    }
    if ((!foundType && !foundStruct && foundConst) || (foundStruct && !foundType)) {
        parserError(l, "Expected type name");
    }
    
    return createTypeInfo(getTypeId(tList, typeName), 0, foundConst);
}

void checkAndConsumeChar(lexer* l, char c) {
    if (l->current.value != c) {
        char* s = malloc(11);
        strcpy(s, "Expected _");
        s[9] = c;
        parserError(l, s);
    }
    nextToken(l);
}

void parserError(lexer* l, char* description) {
    fprintf(stderr, "Parser error in file %s line %d at text %s\n%s\n", l->filename, l->lineno, l->current.lexeme, description);
    fclose(l->infile);
    fclose(l->outfile);
    remove(l->outfilename);
    exit(1);
}

void typeError(lexer* l, char* description, char* issue) {
    fprintf(stderr, "Type checking error in file %s line %d\n%s %s\n", l->filename, l->lineno, description, issue);
    fclose(l->infile);
    fclose(l->outfile);
    remove(l->outfilename);
    exit(1);
}

void writeType(lexer*l, ASTNode* node) {
    fprintf(l->outfile, "File %s Line %d: expression has type ", l->filename, l->lineno);
    if (node->type.isConst) {
        fprintf(l->outfile, "const ");
    }
    if (node->type.t > 3) {
        fprintf(l->outfile, "struct ");
    }
    fprintf(l->outfile, "%s", tList->names[node->type.t]);
    if (node->type.isArray) {
        fprintf(l->outfile, "[]");
    }
    fprintf(l->outfile, "\n");
}
