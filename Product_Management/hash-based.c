/* File Name   : hash-based.c
 * Group Project: Product and Courier Management System
 * Course      : SENG1050 – DATA STRUCTURES
 * Description : contains functions related to hashing
 *
 * Author      : Muhammed Ammar and Ayomide Akinyimika
 * Date        : 11 December 2026
  *****************************************************************************/

#include "header.h"

unsigned long createHash(unsigned char* str)
{
    unsigned long hash = 5381;
    int c;

    while (c = *str++)
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % HASHTABLE_SIZE;
}

/******************************************************************************
 * Function    : initializeHashTable
 * Description : initializes the table
 * Parameters  :
 *
 * Returns     :
 *****************************************************************************/

void initializeHashTable(void) {
	for (int i = 0; i < HASHTABLE_SIZE; i++) {
		hashTable[i] = NULL;
	}
}



