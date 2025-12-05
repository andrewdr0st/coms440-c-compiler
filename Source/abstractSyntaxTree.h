#ifndef ABSTRACT_SYNTAX_TREE_H
#define ABSTRACT_SYNTAX_TREE_H

#include "types.h"

typedef struct ASTNode ASTNode;

typedef enum {
    LITERAL,
    VAR,
    ARRAY_ACCESS,
    MEMBER_ACCESS,
    VAR_DEC,
    VAR_DEC_ASSIGN,
    VAR_DEC_ARRAY,
    STRUCT_DEC,
    ASSIGNMENT,
    UNARY_OP,
    BINARY_OP,
    TERNARY_OP,
    FUNCTION_DEC,
    FUNCTION_DEF,
    FUNCTION_CALL,
    STATEMENT_BLOCK,
    IF,
    IF_ELSE,
    FOR,
    WHILE,
    DO_WHILE,
    CONTROL_FLOW,
    RETURN,
    ROOT
} ASTNodeType;

typedef struct {
    char* value;
} ASTLiteralNode;

typedef struct {
    char* name;
} ASTVarNode;

typedef struct {
    ASTNode* array;
    ASTNode* index;
} ASTArrayAccessNode;

typedef struct {
    ASTNode* object;
    char* member;
} ASTMemberAccessNode;

typedef struct {
    char* type;
    int constant;
    ASTNode** decList;
    int count;
} ASTVarDecNode;

typedef struct {
    char* name;
    ASTNode* length;
} ASTVarDecArrayNode;

typedef struct {
    char* name;
    char** typeList;
    ASTNode** varList;
    int count;
} ASTStructDecNode;

typedef struct {
    char* name;
    ASTNode* value;
} ASTVarDecAssignNode;

typedef struct {
    ASTNode* target;
    ASTNode* value;
} ASTAssignNode;

typedef struct {
    int op;
    ASTNode* expr;
} ASTUnaryOpNode;

typedef struct {
    int op;
    ASTNode* left;
    ASTNode* right;
} ASTBinaryOpNode;

typedef struct {
    ASTNode* left;
    ASTNode* middle;
    ASTNode* right;
} ASTTernaryOpNode;

typedef struct {
    char* name;
    ASTNode** params;
    int paramCount;
} ASTFunctionDecNode;

typedef struct {
    ASTNode* functionDec;
    ASTNode* body;
} ASTFunctionDefNode;

typedef struct {
    char* name;
    ASTNode** args;
    int argCount;
} ASTFunctionCallNode;

typedef struct {
    ASTNode** statements;
    int count;
} ASTStatementBlockNode;

typedef struct {
    ASTNode* condition;
    ASTNode* body;
} ASTIfNode;

typedef struct {
    ASTNode* condition;
    ASTNode* ifBody;
    ASTNode* elseBody;
} ASTIfElseNode;

typedef struct {
    ASTNode* expr1;
    ASTNode* expr2;
    ASTNode* expr3;
    ASTNode* body;
} ASTForNode;

typedef struct {
    ASTNode* condition;
    ASTNode* body;
} ASTWhileNode;

typedef struct {
    ASTNode* condition;
    ASTNode* body;
} ASTDoWhileNode;

typedef struct {
    int type;
} ASTControlFlowNode;

typedef struct {
    ASTNode* value;
} ASTReturnNode;

typedef struct {
    ASTNode** nodes;
    int count;
} ASTRootNode;

struct ASTNode {
    ASTNodeType nodeType;
    typeInfo type;
    union {
        ASTLiteralNode literal;
        ASTVarNode var;
        ASTArrayAccessNode arrayAccess;
        ASTMemberAccessNode memberAccess;
        ASTVarDecNode varDec;
        ASTVarDecArrayNode varDecArray;
        ASTStructDecNode structDec;
        ASTVarDecAssignNode varDecAssign;
        ASTAssignNode assignment;
        ASTUnaryOpNode unaryOp;
        ASTBinaryOpNode binaryOp;
        ASTTernaryOpNode ternaryOp;
        ASTFunctionDecNode functionDec;
        ASTFunctionDefNode functionDef;
        ASTFunctionCallNode functionCall;
        ASTStatementBlockNode statementBlock;
        ASTIfNode ifStatement;
        ASTIfElseNode ifElseStatement;
        ASTForNode forLoop;
        ASTWhileNode whileLoop;
        ASTDoWhileNode doWhileLoop;
        ASTControlFlowNode controlFlow;
        ASTReturnNode returnStatement;
        ASTRootNode program;
    } node;
};

ASTNode* createLiteralNode(char*, typeInfo);
ASTNode* createVarNode(char*, typeInfo);
ASTNode* createArrayAccessNode(ASTNode*, ASTNode*);
ASTNode* createMemberAccessNode(ASTNode*, char*);
ASTNode* createVarDecNode(char*, int, ASTNode**, int);
ASTNode* createVarDecArrayNode(char*, ASTNode*);
ASTNode* createStructDecNode(char*, char**, ASTNode**, int);
ASTNode* createVarDecAssignNode(char*, ASTNode*);
ASTNode* createAssignmentNode(ASTNode*, ASTNode*);
ASTNode* createUnaryOpNode(int, ASTNode*);
ASTNode* createBinaryOpNode(int, ASTNode*, ASTNode*);
ASTNode* createTernaryOpNode(ASTNode*, ASTNode*, ASTNode*);
ASTNode* createFunctionDecNode(char*, ASTNode**, int, typeInfo);
ASTNode* createFunctionDefNode(ASTNode*, ASTNode*);
ASTNode* createFunctionCallNode(char*, ASTNode**, int);
ASTNode* createStatementBlockNode(ASTNode**, int);
ASTNode* createIfNode(ASTNode*, ASTNode*);
ASTNode* createIfElseNode(ASTNode*, ASTNode*, ASTNode*);
ASTNode* createForLoopNode(ASTNode*, ASTNode*, ASTNode*, ASTNode*);
ASTNode* createWhileLoopNode(ASTNode*, ASTNode*);
ASTNode* createDoWhileLoopNode(ASTNode*, ASTNode*);
ASTNode* createControlFlowNode(int);
ASTNode* createReturnNode(ASTNode*);
ASTNode* createProgramNode(ASTNode**, int);
void deleteNode(ASTNode*);
void printAST(ASTNode*, int);

#endif