/* File Name   : header.h
 * Group Project: Product and Courier Management System
 * Course      : SENG1050 – DATA STRUCTURES
 * Description : contains headers, structures and function protytypes used in the program
 *
 * Author      : Muhammed Ammar and Ayomide Akinyimika
 * Date        : 11 December 2026
  *****************************************************************************/




#ifndef HEADER_H
#define HEADER_H

#pragma warning(disable:4996)
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct Parcel
{
	char* country;
	int weight;
	float  valuation;

	// for bst
	struct Parcel* left;
	struct Parcel* right;
} Parcel;

void printMenu();

#define HASHTABLE_SIZE 127

Parcel* hashTable[HASHTABLE_SIZE];


unsigned long createHash(unsigned char* str);
struct Parcel* node;

// Function Prototypes
Parcel* InitializeNode(char* country, int weight, int valuation);
Parcel* insertNode(Parcel* root, Parcel* newNode);
void initializeHashTable(void);
void printBst(Parcel* root);

void searchCountry(Parcel* root, char country);
Parcel* displayHigherWeight();
Parcel* displayLowerWeight();
Parcel* findLightest();
Parcel* findHeaviest();
int calculateTotals();
Parcel* findCheapest();
Parcel* findMostExpensive();

#endif