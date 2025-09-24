#include "bitset.h"
#include <stdlib.h>
#include <string.h>

bitset createBitset(char* characters) {
    bitset bs = malloc(BITSET_LEN);
    if (!bs) return NULL;
    memset(bs, 0, BITSET_LEN);

    char* ptr = characters;
    while (*ptr) {
        bs[*ptr / 8] |= 1U << (*ptr % 8);
        ptr++;
    }

    return bs;
}

void deleteBitset(bitset bs) {
    free(bs);
}

int checkBitset(bitset bs, char c) {
    return bs[c / 8] & 1U << (c % 8);
}
