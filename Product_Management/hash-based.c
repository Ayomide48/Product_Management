#include "header.h"

// Define the hash table
Parcel* hashTable[HASHTABLE_SIZE] = { NULL };

unsigned long createHash(unsigned char* str)
{
    unsigned long hash = 5381;
    int c;

    while ((c = *str++) != 0)
    {
        hash = ((hash << 5) + hash) + c;
    }

    return hash % HASHTABLE_SIZE;
}