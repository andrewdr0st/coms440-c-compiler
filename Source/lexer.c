#include "lexer.h"
#include "bitset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_KEYWORDS 16
#define KEYWORD_MAX_LEN 10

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

bitset whitespaceBitset;
bitset symbolBitset;
bitset letterBitset;
bitset digitBitset;
bitset hexBitset;

void initBitsets() {
    whitespaceBitset = createBitset(" \n\t\r");
    symbolBitset = createBitset("!\%&()*+,-./:;<=>?[]{|}~");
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
    printf("%s", outfilename);
    strcat(outfilename, ".lexer");
    l->outfile = fopen(outfilename, "w");
    if (!l->outfile) {
        fprintf(stderr, "unable to create output file %s\n", outfilename);
        exit(1);
    }

    l->lineno = 1;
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
}

void writeToken(lexer* l) {
    if (!l) return;
    fprintf(l->outfile, "File %s Line %d Token %d Text %s\n", l->filename, l->lineno, l->current.value, l->current.lexeme);
}