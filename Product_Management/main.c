/* File Name   : main.c
 * Group Project: Product and Courier Management System
 * Course      : SENG1050 – DATA STRUCTURES 
 * Description : USE TREE DATA STRUCTURE TO MANAGE VARIOUS PRODUCT AND DISPLAY OUTPUT BASED ON
SPECIFIC REQUIREMENTS
 *
 * Author      : Muhammed Ammar and Ayomide Akinyimika
 * Date        : 11 December 2026
  *****************************************************************************/


#include "header.h"


  /******************************************************************************
	* Function    : printMenu
	* Description : prints the menu for the user to see
	* Parameters  :
	*
	* Returns     :
   *****************************************************************************/
void printMenu() {
	printf(
		"Choose One option (1-6):\n"
		"1. Enter country name and display all the parcels details:\n"
		"2. Enter country and weight pair:\n"
		" 3. Display the total parcel load and valuation for the country:\n"
		"4. Enter the country name and display cheapest and most expensive parcel’s details\n"
		"5. Enter the country name and display lightest and heaviest parcel for the country\n"
		"6. Exit the application.");
}

int main(void) {
	printf("-----------------------Welcome-----------------------");
}