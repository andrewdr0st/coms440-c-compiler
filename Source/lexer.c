#include "lexer.h"
#include "bitset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_KEYWORDS 16
#define KEYWORD_MAX_LEN 10
#define NUM_TYPES 4
#define TYPE_MAX_LEN 6

const char keywordLexemes[NUM_KEYWORDS][KEYWORD_MAX_LEN] = {
    "const",
    "struct",
    "for",
    "while",
    "do",
    "if",
    "else",
    "break",
    "continue",
    "return",
    "switch",
    "case",
    "default",
    "true",
    "false",
    "bool"
};

const char typeLexems[NUM_TYPES][TYPE_MAX_LEN] = {
    "void",
    "char",
    "int",
    "float"
};

bitset symbolBitset;
bitset letterBitset;
bitset digitBitset;
bitset hexBitset;

void initBitsets() {
    symbolBitset = createBitset("!\%&())*+,-./:;<=>?[]{|}~");
    letterBitset = createBitset("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_");
    digitBitset = createBitset("1234567890");
    hexBitset = createBitset("1234567890abcdefABCDEF");
}

lexer* createLexer(const char* filename) {
    lexer* l = malloc(sizeof(lexer));
    if (!l) return NULL;

    l->filename = filename;
    l->infile = fopen(filename, "r");
    if (!l->infile) {
        fprintf(stderr, "Unable to open file %s\n", filename);
        exit(1);
    }

    char* outfilename = malloc(strlen(filename) + 6);
    strcpy(outfilename, filename);
    char* dot = strrchr(outfilename, '.');
    if (dot) *dot = '\0';
    strcat(outfilename, ".lexer");
    l->outfile = fopen(outfilename, "w");
    if (!l->outfile) {
        fprintf(stderr, "unable to create output file %s\n", outfilename);
        exit(1);
    }

    l->lineno = 1;
    l->finished = 0;
    return l;
}

void destroyLexer(lexer* l) {
    if (!l) return;
    fclose(l->infile);
    fclose(l->outfile);
    free(l);
}

void nextToken(lexer* l) {
    if (!l) return;

    char c;
    l->current.lexeme = malloc(LEXEME_MAX_LEN);
    while(1) {
        c = fgetc(l->infile);

        //printf("%c\n", c);

        if (c == EOF) {
            l->finished = 1;
            return;
        }

        if (c == '\n') {
            l->lineno++;
            continue;
        }
        if (c == ' ' || c == '\t' || c == '\r') continue;

        if (checkBitset(symbolBitset, c)) {
            if (!check2charOp(l, c)) {
                l->current.value = c;
                l->current.lexeme[0] = c;
                l->current.lexeme[1] = '\0';
            }
            return;
        }
    }
}

void writeToken(lexer* l) {
    if (!l) return;
    fprintf(l->outfile, "File %s Line %d Token %d Text %s\n", l->filename, l->lineno, l->current.value, l->current.lexeme);
}

int check2charOp(lexer* l, char c) {
    int val = 0;
    char c2 = fgetc(l->infile);
    if (c == '=' && c2 == '=') {
        val = EQ_EQ_VAL;
    } else if (c == '+') {
        if (c2 == '=') {
            val = PLUS_EQ_VAL;
        } else if (c2 == '+') {
            val = PLUS_PLUS_VAL;
        }
    } else if (c == '-') {
        if (c2 == '=') {
            val = MINUS_EQ_VAL;
        } else if (c2 == '-') {
            val = MINUS_MINUS_VAL;
        } else if (c2 == '>') {
            val = ARROW_VAL;
        }
    } else if (c == '*' && c2 == '=') {
        val = MULT_EQ_VAL;
    } else if (c == '/' && c2 == '=') {
        val = DIV_EQ_VAL;
    } else if (c == '%' && c2 == '=') {
        val = MOD_EQ_VAL;
    } else if (c == '!' && c2 == '=') {
        val = NOT_EQ_VAL;
    } else if (c == '>' && c2 == '=') {
        val = GREATER_EQ_VAL;
    } else if (c == '<' && c2 == '=') {
        val = LESS_EQ_VAL;
    } else if (c == '|' && c2 == '|') {
        val = OR_OR_VAL;
    } else if (c == '&' && c2 == '&') {
        val = AND_AND_VAL;
    }
    if (val) {
        l->current.value = val;
        l->current.lexeme[0] = c;
        l->current.lexeme[1] = c2;
        l->current.lexeme[2] = '\0';
    } else {
        ungetc(c2, l->infile);
    }
    return val;
}