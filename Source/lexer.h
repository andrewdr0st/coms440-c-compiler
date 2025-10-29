#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

#define LEXEME_MAX_LEN 1024
#define IDEN_MAX_LEN 48
#define NUM_LIT_MAX_LEN 48
#define STR_LIT_MAX_LEN 1024

#define MAX_FILE_RECURSION 256

#define TYPE_VAL 301
#define CHAR_LIT_VAL 302
#define INT_LIT_VAL 303
#define REAL_LIT_VAL 304
#define STR_LIT_VAL 305
#define IDEN_VAL 306
#define HEX_VAL 307
#define BOOL_OP_VAL 308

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
#define UNARY_MINUS_VAL 367
#define CAST_VAL 368

typedef struct {
    unsigned value;
    char* lexeme;
} token;

typedef struct {
    char* filename;
    char* outfilename;
    FILE* infile;
    FILE* outfile;
    unsigned lineno;
    token current;
    int finished;
} lexer;

typedef struct {
    char* filename;
    FILE* infile;
    unsigned lineno;
} lexerState;

void initBitsets();
void destroyBitsets();
lexer* createLexer(char*);
void destroyLexer(lexer*);
void nextToken(lexer*);
void writeToken(lexer*);
void lexerError(lexer*, char*);
int check2charOp(lexer*, char);
char* copyLexeme(lexer*);

#endif