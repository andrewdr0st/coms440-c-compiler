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