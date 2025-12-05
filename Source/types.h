#ifndef TYPES_H
#define TYPES_H

#define TYPE_LIST_INIT_LENGTH 8
#define TYPE_LIST_STRUCT_OFFSET 4

#define VOID_TYPE_ID 0
#define CHAR_TYPE_ID 1
#define INT_TYPE_ID 2
#define FLOAT_TYPE_ID 3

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

typeInfo createTypeInfo(int t, char isArray, char isConst);
typeList* createTypeList();
int getTypeId(typeList* list, char* name);

#endif