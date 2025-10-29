#include "parser.h"
#include "lexer.h"
#include "abstractSyntaxTree.h"
#include "astStack.h"
#include "operators.h"
#include <stdio.h>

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
    
}

void parserError(lexer* l, char* description) {
    fprintf(stderr, "Parser error in file %s line %d at text %s\n%s\n", l->filename, l->lineno, l->current.lexeme, description);
    fclose(l->infile);
    fclose(l->outfile);
    remove(l->outfilename);
    exit(1);
}
