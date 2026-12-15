/* File Name : header.h
 * Group Project: Product and Courier Management System
 * Course : SENG1050 - DATA STRUCTURES
 * Description : contains headers, structures and function prototypes
 *
 * Author : Muhammed Ammar and Ayomide Akinyimika
 * Date : 11 December 2026
 *****************************************************************************/

#ifndef HEADER_H
#define HEADER_H

#pragma warning(disable:4996)

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define HASHTABLE_SIZE 127

typedef struct Parcel
{
    char* country;
    int weight;
    float valuation;

    // Binary Search Tree pointers
    struct Parcel* left;
    struct Parcel* right;

} Parcel;

// Main functions
void printMenu(void);
int loadParcels(Parcel* hashTable[]);

// Hash table functions

unsigned long createHash(unsigned char* str);
void initializeHashTable(Parcel* hashTable[]);


// Binary Search Tree functions
Parcel* InitializeNode(char* country, int weight, float valuation);

Parcel* insertNode(Parcel* root, Parcel* newNode);

void printBst(Parcel* root);

void searchCountry(Parcel* root, char* country);


void calculateTotals(Parcel* root, char* country,
    int* totalWeight, float* totalValue);


// Other planned functions
Parcel* displayHigherWeight();
Parcel* displayLowerWeight();

Parcel* findLightest(Parcel* root, char* country);
Parcel* findHeaviest(Parcel* root, char* country);

Parcel* findCheapest(Parcel* root, char* country);
Parcel* findMostExpensive(Parcel* root, char* country);

void freeTree(Parcel* root);

int searchByWeight(Parcel* root, char* country,
    int weight, bool higher);

#endif