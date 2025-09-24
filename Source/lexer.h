#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

#define TYPE_VAL 301
#define TYPE_LEX "Type"
#define CHAR_LIT_VAL 302
#define CHAR_LIT_LEX "Character literal"
#define INT_LIT_VAL 303
#define INT_LIT_LEX "Integer literal"
#define REAL_LIT_VAL 304
#define REAL_LIT_LEX "Real literal"
#define STR_LIT_VAL 305
#define STR_LIT_LEX "String literal"
#define IDEN_VAL 306
#define IDEN_LEX "Identifier"
#define HEX_VAL 307
#define HEX_LEX "Hexadecimal number"
#define BOOL_OP_VAL 308
#define BOOL_OP_LEX "Boolean operation"

#define EQ_EQ_VAL 351
#define NOT_EQ_VAL 352
#define GREATER_EQ_VAL 353
#define LESS_EQ_VAL 354
#define PLUS_PLUS_VAL 355
#define MINUS_MINUS_VAL 356
#define OR_OR_VAL 357
#define AND_AND_VAL 358
#define PLUS_EQ_VAL 361
#define MINUS_EQ_VAL 362
#define MULT_EQ_VAL 363
#define DIV_EQ_VAL 364
#define ARROW_VAL 365
#define MOD_EQ_VAL 366

#define NUM_KEYWORDS 16
#define KEYWORD_MAX_LEN 10

const char keywords[NUM_KEYWORDS][KEYWORD_MAX_LEN] = {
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

typedef struct {
    unsigned value;
    const char* lexeme;
} token;

typedef struct {
    const char* filename;
    FILE* file;
    unsigned lineno;
    token current;
} lexer;

#endif