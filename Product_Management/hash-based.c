#include "header.h"

/******************************************************************************
 * Function : createHash
 * Description : generates a hash index for a country name
 * Parameters : unsigned char* str
 * Returns : hash index between 0 and 126
 *****************************************************************************/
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

/******************************************************************************
 * Function : initializeHashTable
 * Description : initializes all 127 hash table buckets to NULL
 * Parameters : Parcel* hashTable[]
 * Returns : void
 *****************************************************************************/
void initializeHashTable(Parcel* hashTable[])
{
    for (int i = 0; i < HASHTABLE_SIZE; i++)
    {
        hashTable[i] = NULL;
    }
}