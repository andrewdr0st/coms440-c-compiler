#ifndef TYPES_H
#define TYPES_H

#define TYPE_LIST_INIT_LENGTH 8
#define TYPE_LIST_STRUCT_OFFSET 4

#define VOID_TYPE_ID 0
#define CHAR_TYPE_ID 1
#define INT_TYPE_ID 2
#define FLOAT_TYPE_ID 3
#define ANY_TYPE_ID -1
#define NUMERIC_TYPE_ID -2
#define INTEGER_TYPE_ID -3

typedef struct {
    int t;
    char isArray;
    char isConst;
} typeInfo;

typedef struct {
    char** names;
    int size;
    int maxSize;
} typeList;

typedef struct {
    typeInfo* stack;
    int size;
    int maxSize;
} typeStack;

typedef struct {
    char** stack;
    int size;
    int maxSize;
} strStack;

typeInfo createTypeInfo(int t, char isArray, char isConst);
int typecmp(typeInfo t1, typeInfo t2);
typeList* createTypeList();
int getTypeId(typeList* list, char* name);
typeStack* createTypeStack();
void pushTypeStack(typeStack*, typeInfo);
typeInfo* convertTypeStackToList(typeStack*);
int checkInputType(int expected, typeInfo in);
typeInfo widen(typeInfo t1, typeInfo t2);
strStack* createStrStack();
void pushStrStack(strStack*, char*);
char** convertStrStackToList(strStack*);
char* typeToJVM(typeInfo);

#endif