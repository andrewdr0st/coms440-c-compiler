#include "types.h"
#include <stdlib.h>
#include <string.h>

typeInfo createTypeInfo(int t, char isArray, char isConst) {
    typeInfo ti;
    ti.t = t;
    ti.isArray = isArray;
    ti.isConst = isConst;
    return ti;
}

int typecmp(typeInfo t1, typeInfo t2) {
    return t1.t == t2.t && t1.isArray == t2.isArray && t1.isConst == t2.isConst;
}

typeList* createTypeList() {
    typeList* list = malloc(sizeof(typeList));
    list->names = malloc(sizeof(char*) * TYPE_LIST_INIT_LENGTH);
    list->maxSize = TYPE_LIST_INIT_LENGTH;
    list->size = TYPE_LIST_STRUCT_OFFSET;
    return list;
}

int getTypeId(typeList* list, char* name) {
    int i;
    for (i = TYPE_LIST_STRUCT_OFFSET; i < list->size; i++) {
        if (strcmp(name, list->names[i]) == 0) {
            return i;
        }
    }
    if (i >= list->maxSize) {
        list->maxSize *= 2;
        list->names = realloc(list->names, list->maxSize * sizeof(char*));
    }
    list->names[i] = strdup(name);
    list->size++;
    return i;
}

typeStack* createTypeStack() {
    typeStack* ts = malloc(sizeof(typeStack));
    ts->size = 0;
    ts->maxSize = TYPE_LIST_INIT_LENGTH;
    ts->stack = malloc(sizeof(typeInfo) * ts->maxSize);
    return ts;
}

void pushTypeStack(typeStack* ts, typeInfo ti) {
    if (ts->size >= ts->maxSize) {
        ts->maxSize *= 2;
        ts->stack = realloc(ts->stack, sizeof(typeInfo) * ts->maxSize);
    }
    ts->stack[ts->size++] = ti;
}

typeInfo* convertTypeStackToList(typeStack* ts) {
    if (ts->size == 0) {
        free(ts);
        return NULL;
    }
    ts->stack = realloc(ts->stack, sizeof(typeInfo) * ts->size);
    typeInfo* list = ts->stack;
    free(ts);
    return list;
}