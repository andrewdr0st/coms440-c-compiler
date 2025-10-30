#include "parser.h"
#include "lexer.h"
#include "abstractSyntaxTree.h"
#include "astStack.h"
#include "operators.h"
#include <stdio.h>
#include <stdlib.h>

ASTNode* parse(lexer* l) {
    nextToken(l);
    ASTNode* ast = parseExpression(l);
    printAST(ast, 0);
    return ast;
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
            args = converAstStackToArray(aStack);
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
    return popAstStack(aStack);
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

void parserError(lexer* l, char* description) {
    fprintf(stderr, "Parser error in file %s line %d at text %s\n%s\n", l->filename, l->lineno, l->current.lexeme, description);
    fclose(l->infile);
    fclose(l->outfile);
    remove(l->outfilename);
    exit(1);
}
