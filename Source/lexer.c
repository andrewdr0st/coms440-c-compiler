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

const char typeLexemes[NUM_TYPES][TYPE_MAX_LEN] = {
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

    l->outfilename = malloc(strlen(filename) + 6);
    strcpy(l->outfilename, filename);
    char* dot = strrchr(l->outfilename, '.');
    if (dot) *dot = '\0';
    strcat(l->outfilename, ".lexer");
    l->outfile = fopen(l->outfilename, "w");
    if (!l->outfile) {
        fprintf(stderr, "Unable to create output file %s\n", l->outfilename);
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
    int comment = 0;
    int commentLine = 0;
    while(1) {
        c = fgetc(l->infile);

        //printf("%c\n", c);

        if (c == EOF) {
            if (comment == 1) {
                l->current.lexeme[0] = '/';
                l->current.lexeme[1] = '*';
                l->current.lexeme[2] = '\0';
                l->lineno = commentLine;
                lexerError(l, "Comment has no closing argument");
            }
            l->finished = 1;
            return;
        }

        if (c == '\n') {
            l->lineno++;
            if (comment == 2) {
                comment = 0;
            }
            continue;
        }

        if (comment == 1) {
            if (c == '*') {
                char nxt = fgetc(l->infile);
                if (nxt == '/') {
                    comment = 0;
                    continue;
                } else {
                    ungetc(nxt, l->infile);
                }
            }
        }

        if (comment) continue;

        if (c == ' ' || c == '\t' || c == '\r') continue;

        if (c == '/') {
            char nxt = fgetc(l->infile);
            if (nxt == '*') {
                comment = 1;
                commentLine = l->lineno;
                continue;
            } else if (nxt == '/') {
                comment = 2;
                continue;
            } else {
                ungetc(nxt, l->infile);
            }
        }

        if (checkBitset(symbolBitset, c)) {
            if (!check2charOp(l, c)) {
                l->current.value = c;
                l->current.lexeme[0] = c;
                l->current.lexeme[1] = '\0';
            }
            return;
        }

        if (checkBitset(letterBitset, c)) {
            l->current.lexeme[0] = c;
            int i = 0;
            char next;
            while(i < IDEN_MAX_LEN) {
                next = fgetc(l->infile);
                if (!(checkBitset(letterBitset, next) || checkBitset(digitBitset, next))) break;
                l->current.lexeme[++i] = next;
            }
            ungetc(next, l->infile);
            l->current.lexeme[++i] = '\0';
            if (i > IDEN_MAX_LEN) {
                lexerError(l, "Identifier exceeds maximum length");
            }
            for (i = 0; i < NUM_TYPES; i++) {
                if (strcmp(l->current.lexeme, typeLexemes[i]) == 0) {
                    l->current.value = TYPE_VAL;
                    return;
                }
            }
            for (i = 0; i < NUM_KEYWORDS; i++) {
                if (strcmp(l->current.lexeme, keywordLexemes[i]) == 0) {
                    l->current.value = 401 + i;
                    return;
                }
            }
            l->current.value = IDEN_VAL;
            return;
        }
    }
}

void writeToken(lexer* l) {
    if (!l) return;
    fprintf(l->outfile, "File %s Line %d Token %d Text %s\n", l->filename, l->lineno, l->current.value, l->current.lexeme);
}

void lexerError(lexer* l, char* description) {
    fprintf(stderr, "Lexer error in file %s line %d at text %s\n%s\n", l->filename, l->lineno, l->current.lexeme, description);
    fclose(l->infile);
    fclose(l->outfile);
    remove(l->outfilename);
    exit(1);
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