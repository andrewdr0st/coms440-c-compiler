#ifndef BITSET_H
#define BITSET_H

#define BITSET_LEN 16

typedef char* bitset;

bitset createBitset(char*);
void deleteBitset(bitset);
int checkBitset(bitset, char);

#endif