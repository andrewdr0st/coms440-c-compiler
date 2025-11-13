#include "lexer.h"
#include "bitset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_KEYWORDS 16
#define KEYWORD_MAX_LEN 10
#define NUM_TYPES 4
#define TYPE_MAX_LEN 6

lexerState* lexStack;
int stackPtr = 0;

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
bitset escapeBitset;

void initBitsets() {
    symbolBitset = createBitset("!\%&())*+,-./:;<=>?[]{|}~");
    letterBitset = createBitset("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_");
    digitBitset = createBitset("1234567890");
    hexBitset = createBitset("1234567890abcdefABCDEF");
    escapeBitset = createBitset("\\abnrt");
}

void destroyBitsets() {
    deleteBitset(symbolBitset);
    deleteBitset(letterBitset);
    deleteBitset(digitBitset);
    deleteBitset(hexBitset);
    deleteBitset(escapeBitset);
}

lexer* createLexer(char* filename, int mode) {
    lexer* l = malloc(sizeof(lexer));
    lexStack = malloc(sizeof(lexerState) * MAX_FILE_RECURSION);
    if (!l) return NULL;

    l->filename = filename;
    l->infile = fopen(filename, "r");
    if (!l->infile) {
        fprintf(stderr, "Unable to open file %s\n", filename);
        exit(1);
    }

    l->outfilename = malloc(strlen(filename) + 6 + mode);
    strcpy(l->outfilename, filename);
    char* dot = strrchr(l->outfilename, '.');
    if (dot) *dot = '\0';
    strcat(l->outfilename, mode ? ".parser" : ".lexer");
    l->outfile = fopen(l->outfilename, "w");
    if (!l->outfile) {
        fprintf(stderr, "Unable to create output file %s\n", l->outfilename);
        exit(1);
    }

    l->lineno = 1;
    l->finished = 0;
    l->current.lexeme = malloc(LEXEME_MAX_LEN + 1);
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
    int comment = 0;
    int commentLine = 0;
    while(1) {
        c = fgetc(l->infile);

        if (c == EOF) {
            if (comment == 1) {
                l->current.lexeme[0] = '/';
                l->current.lexeme[1] = '*';
                l->current.lexeme[2] = '\0';
                l->lineno = commentLine;
                lexerError(l, "Comment has no closing argument");
            }
            if (stackPtr > 0) {
                fclose(l->infile);
                free(l->filename);
                lexerState ls = lexStack[--stackPtr];
                l->filename = ls.filename;
                l->infile = ls.infile;
                l->lineno = ls.lineno;
                continue;
            }
            l->finished = 1;
            l->current.value = EOF;
            l->current.lexeme[0] = 'E';
            l->current.lexeme[1] = 'O';
            l->current.lexeme[2] = 'F';
            l->current.lexeme[3] = '\0';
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
            char nxt;
            while(i < IDEN_MAX_LEN) {
                nxt = fgetc(l->infile);
                if (!(checkBitset(letterBitset, nxt) || checkBitset(digitBitset, nxt))) break;
                l->current.lexeme[++i] = nxt;
            }
            ungetc(nxt, l->infile);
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

        if (checkBitset(digitBitset, c)) {
            int i = 0;
            int dotFound = 0;
            int eFound = 0;
            int signFound = 0;
            int realErr = 0;
            char nxt;
            if (c == '0') {
                nxt = fgetc(l->infile);
                if (nxt == 'x' || nxt == 'X') {
                    l->current.lexeme[0] = '0';
                    l->current.lexeme[1] = nxt;
                    l->current.value = HEX_VAL;
                    i = 1;
                    while (i <= NUM_LIT_MAX_LEN) {
                        nxt = fgetc(l->infile);
                        l->current.lexeme[++i] = nxt;
                        if (!checkBitset(hexBitset, nxt)) break;
                    }
                    ungetc(nxt, l->infile);
                    l->current.lexeme[i] = '\0';
                    if (i == 2) {
                        lexerError(l, "Hex number is missing value");
                    } else if (i > NUM_LIT_MAX_LEN) {
                        lexerError(l, "Number exceeds maximum length");
                    }
                    long decimal = strtol(l->current.lexeme, NULL, 16);
                    sprintf(l->current.lexeme, "%ld", decimal);
                    return;
                } else {
                    ungetc(nxt, l->infile);
                }
            }
            l->current.value = INT_LIT_VAL;
            l->current.lexeme[0] = c;
            while(i <= NUM_LIT_MAX_LEN) {
                nxt = fgetc(l->infile);
                l->current.lexeme[++i] = nxt;
                if (nxt == '.') {
                    if (eFound) {
                        l->current.lexeme[++i] = '\0';
                        lexerError(l, "Decimal point cannot occur in exponent");
                    } else if (dotFound) {
                        l->current.lexeme[++i] = '\0';
                        lexerError(l, "Number contains two .'s");
                    }
                    dotFound = 1;
                    realErr = 1;
                    l->current.value = REAL_LIT_VAL;
                } else if (nxt == 'e' || nxt == 'E') {
                    if (eFound) {
                        l->current.lexeme[++i] = '\0';
                        lexerError(l, "Number contains two exponents");
                    } else if (realErr == 1) {
                        l->current.lexeme[++i] = '\0';
                        lexerError(l, "Number is missing fractional component");
                    }
                    eFound = 1;
                    realErr = 2;
                    l->current.value = REAL_LIT_VAL;
                } else if (!signFound && realErr == 2 && (nxt == '+' || nxt == '-')) {
                    signFound = 1;
                    realErr = 3;
                } else if (!checkBitset(digitBitset, nxt)) {
                    break;
                } else {
                    realErr = 0;
                }
            }
            ungetc(nxt, l->infile);
            l->current.lexeme[i] = '\0';
            if (i > NUM_LIT_MAX_LEN) {
                lexerError(l, "Number exceeds maximum length");
            } else if (realErr == 1) {
                lexerError(l, "Number is missing fractional component");
            } else if (realErr == 2 || realErr == 3) {
                lexerError(l, "Exponent value is empty");
            }
            return;
        }

        if (c == '\'') {
            int endptr = 2;
            l->current.lexeme[0] = c;
            l->current.value = CHAR_LIT_VAL;
            char nxt = fgetc(l->infile);
            l->current.lexeme[1] = nxt;
            if (nxt == EOF || nxt == '\n') {
                l->current.lexeme[1] = '\0';
                lexerError(l, "Unclosed character literal");
            }
            if (nxt == '\'') {
                l->current.lexeme[2] = '\0';
                lexerError(l, "Character literal contains no character");
            } else if (nxt == '\\') {
                nxt = fgetc(l->infile);
                l->current.lexeme[2] = nxt;
                if (!(nxt == '\'' || checkBitset(escapeBitset, nxt))) {
                    l->current.lexeme[3] = '\0';
                    lexerError(l, "Invalid escape character");
                }
                endptr = 3;
            }
            nxt = fgetc(l->infile);
            l->current.lexeme[endptr] = nxt;
            l->current.lexeme[endptr + 1] = '\0';
            if (nxt != '\'') {
                lexerError(l, "Character literal is too long");
            }
            return;
        }

        if (c == '"') {
            l->current.lexeme[0] = c;
            l->current.value = STR_LIT_VAL;
            int i = 1;
            int wasEscape = 0;
            char nxt;
            while (i <= STR_LIT_MAX_LEN) {
                nxt = fgetc(l->infile);
                l->current.lexeme[i++] = nxt;
                if (nxt == EOF || nxt == '\n') {
                    l->current.lexeme[i - 1] = '\0';
                    lexerError(l, "Unclosed string literal");
                }
                if (wasEscape) {
                    if (!(nxt == '"' || checkBitset(escapeBitset, nxt))) {
                        l->current.lexeme[i] = '\0';
                        lexerError(l, "Invalid escape character");
                    }
                    wasEscape = 0;
                    continue;
                }
                if (nxt == '\\') {
                    wasEscape = 1;
                    continue;
                }
                if (nxt == '"') break;
            }
            if (i > STR_LIT_MAX_LEN) {
                l->current.lexeme[STR_LIT_MAX_LEN] = '\0';
                lexerError(l, "String exceeds maximum length");
            }
            l->current.lexeme[i] = '\0';
            return;
        }

        if (c == '^') {
            l->current.value = BOOL_OP_VAL;
            l->current.lexeme[0] = c;
            char nxt = fgetc(l->infile);
            if (nxt == '=') {
                l->current.lexeme[1] = nxt;
                l->current.lexeme[2] = '\0';
            } else {
                ungetc(nxt, l->infile);
                l->current.lexeme[1] = '\0';
            }
            return;
        }

        if (c == '#') {
            int i = 0;
            char nxt;
            l->current.lexeme[i++] = c;
            while (i < LEXEME_MAX_LEN) {
                nxt = fgetc(l->infile);
                if (nxt == '"') break;
                l->current.lexeme[i++] = nxt;
            }
            l->current.lexeme[i] = '\0';
            if (!(strcmp(l->current.lexeme, "#include") || strcmp(l->current.lexeme, "# include") || strcmp(l->current.lexeme, "#include ") || strcmp(l->current.lexeme, "# include "))) {
                lexerError(l, "Invalid # directive");
            }
            int j = 0;
            while (i < LEXEME_MAX_LEN) {
                nxt = fgetc(l->infile);
                if (nxt == '"') break;
                l->current.lexeme[j++] = nxt;
                i++;
            }
            l->current.lexeme[j] = '\0';
            lexerState ls;
            ls.infile = l->infile;
            ls.filename = l->filename;
            ls.lineno = l->lineno;
            lexStack[stackPtr++] = ls;
            if (stackPtr >= MAX_FILE_RECURSION) {
                lexerError(l, "Maximum file recursion reached");
            }
            l->infile = malloc(sizeof(FILE*));
            l->infile = fopen(l->current.lexeme, "r");
            if (!l->infile) {
                fprintf(stderr, "Unable to open file %s\n", l->current.lexeme);
                fclose(l->outfile);
                remove(l->outfilename);
                exit(1);
            }
            l->lineno = 1;
            l->filename = malloc(strlen(l->current.lexeme));
            strcpy(l->filename, l->current.lexeme);
            continue;
        }

        l->current.lexeme[0] = c;
        l->current.lexeme[1] = '\0';
        lexerError(l, "Unrecognized character");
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

char* copyLexeme(lexer* l) {
    char* s = malloc(strlen(l->current.lexeme) + 1);
    strcpy(s, l->current.lexeme);
    return s;
}
