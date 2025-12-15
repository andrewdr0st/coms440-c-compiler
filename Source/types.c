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
    return t1.t == t2.t && t1.isArray == t2.isArray;
}

typeList* createTypeList() {
    typeList* list = malloc(sizeof(typeList));
    list->names = malloc(sizeof(char*) * TYPE_LIST_INIT_LENGTH);
    list->maxSize = TYPE_LIST_INIT_LENGTH;
    list->size = TYPE_LIST_STRUCT_OFFSET;
    list->names[VOID_TYPE_ID] = strdup("void");
    list->names[CHAR_TYPE_ID] = strdup("char");
    list->names[INT_TYPE_ID] = strdup("int");
    list->names[FLOAT_TYPE_ID] = strdup("float");
    return list;
}

int getTypeId(typeList* list, char* name) {
    int i;
    for (i = 0; i < list->size; i++) {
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

int checkInputType(int expected, typeInfo in) {
    if (expected == ANY_TYPE_ID) {
        return 1;
    } else if (expected == INTEGER_TYPE_ID) {
        if (in.isArray) {
            return 0;
        }
        return (in.t == CHAR_TYPE_ID || in.t == INT_TYPE_ID);
    } else if (expected == NUMERIC_TYPE_ID) {
        if (in.isArray) {
            return 0;
        }
        return (in.t == CHAR_TYPE_ID || in.t == INT_TYPE_ID || in.t == FLOAT_TYPE_ID);
    } else {
        if (in.isArray) {
            return 0;
        }
        return in.t == expected;
    }
}

typeInfo widen(typeInfo t1, typeInfo t2) {
    typeInfo t = {0, 0, 0};
    if (!(t1.t == CHAR_TYPE_ID || t1.t == INT_TYPE_ID || t1.t == FLOAT_TYPE_ID) || t1.isArray) {
        return t;
    }
    if (!(t2.t == CHAR_TYPE_ID || t2.t == INT_TYPE_ID || t2.t == FLOAT_TYPE_ID) || t2.isArray) {
        return t;
    }
    if (t1.t > t2.t) {
        t.t = t1.t;
    } else {
        t.t = t2.t;
    }
    return t;
}

strStack* createStrStack() {
    strStack* st = malloc(sizeof(strStack));
    st->size = 0;
    st->maxSize = TYPE_LIST_INIT_LENGTH;
    st->stack = malloc(sizeof(char*) * st->maxSize);
    return st;
}

void pushStrStack(strStack* st, char* s) {
    if (st->size >= st->maxSize) {
        st->maxSize *= 2;
        st->stack = realloc(st->stack, sizeof(char*) * st->maxSize);
    }
    st->stack[st->size++] = s;
}

char** convertStrStackToList(strStack* st) {
    if (st->size == 0) {
        free(st);
        return NULL;
    }
    st->stack = realloc(st->stack, sizeof(char*) * st->size);
    char** list = st->stack;
    free(st);
    return list;
}

char* typeToJVM(typeInfo ti) {
    if (ti.isArray) {
        if (ti.t == CHAR_TYPE_ID) {
            return "[C";
        } else if (ti.t == INT_TYPE_ID) {
            return "[I";
        } else if (ti.t == FLOAT_TYPE_ID) {
            return "[F";
        }
    } else {
        if (ti.t == CHAR_TYPE_ID) {
            return "C";
        } else if (ti.t == INT_TYPE_ID) {
            return "I";
        } else if (ti.t == FLOAT_TYPE_ID) {
            return "F";
        }
    }
    return "V";
}
