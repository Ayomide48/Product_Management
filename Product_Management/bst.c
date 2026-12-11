/* File Name   : bst.c
 * Group Project: Product and Courier Management System
 * Course      : SENG1050 – DATA STRUCTURES
 * Description : contains functions related to binary tree search
 *
 * Author      : Muhammed Ammar and Ayomide Akinyimika
 * Date        : 11 December 2026
  *****************************************************************************/

#include "header.h"


void printMenu() {
	printf("-----------------Welcome-----------------\n"
		"Choose One option (1-6):\n"
		"1. Enter country name and display all the parcels details:\n"
		"2. Enter country and weight pair:\n"
		" 3. Display the total parcel load and valuation for the country:\n"
		"4. Enter the country name and display cheapest and most expensive parcel’s details\n"
		"5. Enter the country name and display lightest and heaviest parcel for the country\n"
		"6. Exit the application.");
}