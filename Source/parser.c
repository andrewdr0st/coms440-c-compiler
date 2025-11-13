#include "parser.h"
#include "lexer.h"
#include "abstractSyntaxTree.h"
#include "astStack.h"
#include "operators.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ASTNode* parse(lexer* l) {
    astStack* stack = createAstStack();
    int count = 0;
    nextToken(l);
    while (!l->finished) {
        pushAstStack(stack, parseFunction(l));
        count++;
    }
    ASTNode* ast = createProgramNode(convertAstStackToArray(stack), count);
    //printAST(ast, 0);
    return ast;
}

ASTNode* parseFunction(lexer* l) {
    ASTNode* node = NULL;
    astStack* stack;

    char* typename = parseType(l);
    if (l->current.value != IDEN_VAL) {
        parserError(l, "Expected an identifier");
    }
    char* ident = copyLexeme(l);
    nextToken(l);

    if (l->current.value == '(') {
        writeParser(l, "function", ident);
        stack = createAstStack();
        int count = 0;
        nextToken(l);
        while (l->current.value != ')') {
            char* t = parseType(l);
            free(t);
            if (l->current.value != IDEN_VAL) {
                parserError(l, "Expected an identifier");
            }
            char* i = copyLexeme(l);
            writeParser(l, "parameter", i);
            nextToken(l);
            if (l->current.value == '[') {
                nextToken(l);
                checkAndConsumeChar(l, ']');
                pushAstStack(stack, createVarDecArrayNode(i, NULL));
            } else {
                pushAstStack(stack, createVarNode(i));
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
        node = createFunctionDecNode(ident, typename, convertAstStackToArray(stack), count);
        if (l->current.value == '{') {
            nextToken(l);
            int count = 0;
            stack = createAstStack();
            while (l->current.value != '}') {
                if (checkType(l)) {
                    char* t = parseType(l);
                    free(t);
                    if (l->current.value != IDEN_VAL) {
                        parserError(l, "Expected an identifier");
                    }
                    char* i = copyLexeme(l);
                    nextToken(l);
                    pushAstStack(stack, parseVarDec(l, i, 1));
                } else {
                    pushAstStack(stack, parseStatement(l));
                }
                count++;
            }
            checkAndConsumeChar(l, '}');
            ASTNode* body = createStatementBlockNode(convertAstStackToArray(stack), count);
            node = createFunctionDefNode(node, body);
        } else {
            checkAndConsumeChar(l, ';');
        }
    } else {
        node = parseVarDec(l, ident, 0);
    }

    return node;
}

ASTNode* parseVarDec(lexer* l, char* ident, int scope) {
    ASTNode* node;
    astStack* stack = createAstStack();
    if (l->current.value == '{') {
        writeParser(l, scope ? "local struct" : "global struct", ident);
        nextToken(l);
        int count = 0;
        while(l->current.value != '}') {
            char* t = parseType(l);
            if (t[0] == 's') {
                if (l->current.value != IDEN_VAL) {
                    parserError(l, "Expected an identifier");
                }
                nextToken(l);
            }
            free(t);
            if (l->current.value != IDEN_VAL) {
                parserError(l, "Expected an identifier");
            }
            while (l->current.value != ';') {
                if (l->current.value != IDEN_VAL) {
                    parserError(l, "Expected an identifier");
                }
                char* i = copyLexeme(l);
                nextToken(l);
                writeParser(l, "member", i);
                if (l->current.value == '[') {
                    nextToken(l);
                    if (l->current.value != INT_LIT_VAL) {
                        parserError(l, "Expected an integer literal");
                    }
                    ASTNode* arrLen = createLiteralNode(copyLexeme(l));
                    nextToken(l);
                    checkAndConsumeChar(l, ']');
                    pushAstStack(stack, createVarDecArrayNode(ident, arrLen));
                } else {
                    pushAstStack(stack, createVarNode(i));
                }
                count++;
                if (l->current.value == ';') {
                    break;
                }
                checkAndConsumeChar(l, ',');
            }
            checkAndConsumeChar(l, ';');
        }
        node = createStructDecNode(ident, NULL, convertAstStackToArray(stack), count);
        nextToken(l);
        checkAndConsumeChar(l, ';');
    } else {
        stack = createAstStack();
        int count = 0;
        while(1) {
            if (l->current.value == '[') {
                nextToken(l);
                if (l->current.value != INT_LIT_VAL) {
                    parserError(l, "Expected an integer literal");
                }
                ASTNode* arrLen = createLiteralNode(copyLexeme(l));
                nextToken(l);
                checkAndConsumeChar(l, ']');
                pushAstStack(stack, createVarDecArrayNode(ident, arrLen));
            } else if (l->current.value == '=') {
                nextToken(l);
                ASTNode* val = parseExpression(l);
                pushAstStack(stack, createVarDecAssignNode(ident, val));
            } else {
                pushAstStack(stack, createVarNode(ident));
            }
            writeParser(l, scope ? "local variable" : "global variable", ident);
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
        node = createVarDecNode(NULL, 0, convertAstStackToArray(stack), count);
    }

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
        node = createControlFlowNode(l->current.value);
        nextToken(l);
        checkAndConsumeChar(l, ';');
    } else if (l->current.value == RETURN_VAL) {
        nextToken(l);
        if (l->current.value != ';') {
            exprNode = parseExpression(l);
        } 
        node = createReturnNode(exprNode);
        checkAndConsumeChar(l, ';');
    } else if (l->current.value == IF_VAL) {
        nextToken(l);
        checkAndConsumeChar(l, '(');
        exprNode = parseExpression(l);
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
        }
        checkAndConsumeChar(l, ';');
        if (l->current.value != ')') {
            exprNode3 = parseExpression(l);
        }
        checkAndConsumeChar(l, ')');
        sBlockNode = parseStatementBlock(l);
        node = createForLoopNode(exprNode, exprNode2, exprNode3, sBlockNode);
    } else if (l->current.value == WHILE_VAL) {
        nextToken(l);
        checkAndConsumeChar(l, '(');
        exprNode = parseExpression(l);
        checkAndConsumeChar(l, ')');
        sBlockNode = parseStatementBlock(l);
        node = createWhileLoopNode(exprNode, sBlockNode);
    } else if (l->current.value == DO_VAL) {
        nextToken(l);
        sBlockNode = parseStatementBlock(l);
        if (l->current.value != WHILE_VAL) {
            parserError(l, "Expected keyword while");
        }
        nextToken(l);
        checkAndConsumeChar(l, '(');
        exprNode = parseExpression(l);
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

ASTNode* parseIdentifier(lexer* l) {
    ASTNode* node;
    ASTNode* idx;
    char* ident = copyLexeme(l);
    nextToken(l);
    int arrAccess = 0;

    if (l->current.value == '[') {
        nextToken(l);
        idx = parseExpression(l);
        if (l->current.value != ']') {
            parserError(l, "Missing closing ]");
        }
        nextToken(l);
        arrAccess = 1;
    } else if (l->current.value == '(') {
        nextToken(l);
        ASTNode** args = NULL;
        int argCount = 0;
        astStack* aStack = createAstStack();
        int fval = l->current.value;
        while(fval != ')') {
            pushAstStack(aStack, parseExpression(l));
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
        node = createFunctionCallNode(ident, args, argCount);
        return node;
    }

    if (l->current.value == '.') {
        nextToken(l);
        if (l->current.value != IDEN_VAL) {
            parserError(l, "Expected an identifier");
        }
        ASTNode* n = parseIdentifier(l);
        node = createMemberAccessNode(n, ident);
    } else {
        node = createVarNode(ident);
    }

    if (arrAccess) {
        ASTNode* tmp = node;
        node = createArrayAccessNode(tmp, idx);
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
            tmp = createLiteralNode(val);
            pushAstStack(aStack, tmp);
            nextToken(l);
            wasOp = 0;
        } else if (l->current.value == IDEN_VAL) {
            if (!wasOp) {
                parserError(l, "Expected operator");
            }
            tmp = parseIdentifier(l);
            pushAstStack(aStack, tmp);
            wasOp = 0;
        } else if (l->current.value == '(') {
            parens++;
            pushOpStack(oStack, getOp('('));
            nextToken(l);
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
    if (opE.operands == 1) {
        if (aStack->current < 0) {
            parserError(l, "Invalid expression");
        }
        pushAstStack(aStack, createUnaryOpNode(opE.op, popAstStack(aStack)));
    } else if (opE.operands == 2) {
        if (aStack->current < 1) {
            parserError(l, "Invalid expression");
        }
        ASTNode* tmp = popAstStack(aStack);
        pushAstStack(aStack, createBinaryOpNode(opE.op, popAstStack(aStack), tmp));
    } else if (opE.operands == 3) {
        if (aStack->current < 2) {
            parserError(l, "Invalid expression");
        }
        if (opE.op == '?' || popOpStack(oStack).op != '?') {
            parserError(l, "? does not have matching :");
        }
        ASTNode* tmp = popAstStack(aStack);
        ASTNode* tmp2 = popAstStack(aStack);
        pushAstStack(aStack, createTernaryOpNode(popAstStack(aStack), tmp2, tmp));
    } else {
        if (aStack->current < 1) {
            parserError(l, "Invalid expression");
        }
        ASTNode* tmp = popAstStack(aStack);
        pushAstStack(aStack, createAssignmentNode(popAstStack(aStack), tmp));
    }
}

int checkType(lexer* l) {
    int val = l->current.value;
    return (val == CONST_VAL || val == STRUCT_VAL || val == TYPE_VAL); 
}

char* parseType(lexer*l) {
    if (!checkType(l)) {
        parserError(l, "Expected type name");
    }
    char** typeComponents = malloc(sizeof(char*) * 3);
    int i = 0;
    int foundType = 0;
    int foundConst = 0;
    int foundStruct = 0;
    while (i < 2) {
        if (l->current.value == TYPE_VAL && !foundType) {
            foundType = 1;
        } else if (l->current.value == CONST_VAL && !foundConst) {
            foundConst = 1;
        } else if (l->current.value == STRUCT_VAL && !foundStruct) {
            foundStruct = 1;
        } else {
            break;
        }
        typeComponents[i++] = copyLexeme(l);
        nextToken(l);
    }
    if (!foundType && !foundStruct && foundConst) {
        parserError(l, "Expected type name");
    }
    /* figure out how to get type name
    int strSize = 0;
    for (int j = 0; j < i; j++) {
        strSize += strlen(typeComponents[j]) + 1;
    }
    char* typeStr = malloc(strSize);
    int k = 0;
    if (i > 0) {
        strcpy()
    }
    typeStr[k] = '\0';
    return typeStr;
    */
   char* tmpType = malloc(2);
   tmpType[0] = foundStruct ? 's' : 't';
   tmpType[1] = '\0';
   return tmpType;
}

void writeParser(lexer* l, char* kind, char* ident) {
    fprintf(l->outfile, "File %s Line %d: %s %s\n", l->filename, l->lineno, kind, ident);
}

void parserError(lexer* l, char* description) {
    fprintf(stderr, "Parser error in file %s line %d at text %s\n%s\n", l->filename, l->lineno, l->current.lexeme, description);
    fclose(l->infile);
    fclose(l->outfile);
    remove(l->outfilename);
    exit(1);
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
