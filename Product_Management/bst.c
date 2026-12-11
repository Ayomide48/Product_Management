/* File Name   : bst.c
 * Group Project: Product and Courier Management System
 * Course      : SENG1050 – DATA STRUCTURES
 * Description : contains functions related to binary tree search
 *
 * Author      : Muhammed Ammar and Ayomide Akinyimika
 * Date        : 11 December 2026
  *****************************************************************************/

#include "header.h"


  /******************************************************************************
	* Function    :InitializeNode
	* Description : initializes the node with the given values
	* Parameters  : char* country, int weight, int valuation
	*
	* Returns     : newNode
   *****************************************************************************/
Parcel* InitializeNode(char* country, int weight, int valuation) {
	struct Parcel* newNode = malloc(sizeof(struct Parcel));

	if (newNode == NULL) {
		printf("No Memory!");
		exit(EXIT_FAILURE);
	}
	//dynamically allocating the name field
	newNode->country = malloc(strlen(country) + 1);


	if ((newNode->country == NULL))
	{
		printf("Memory allocation failed\n");
		free(newNode);
		return NULL;
	}

	strcpy(newNode->country, country);
	newNode->weight = weight;
	newNode->valuation = valuation;
	newNode->left = NULL;
	newNode->right = NULL;
	return newNode;
}

/******************************************************************************
  * Function    :insertNode
  * Description : inserts node in the bst based on weight
  * Parameters  :
  *
  * Returns     :
 *****************************************************************************/
Parcel* insertNode(Parcel* root, Parcel* newNode) {
    if (root == NULL) { // This means your tree is empty, create a new node and treat it as root
        return newNode;
    }

	//Check if you should insert the node to the left or right of the current node based on weight
    if (newNode->weight < root->weight) {
        root->left = insert(root->left, newNode);
    }
    else if (newNode->weight > root->weight) {
        root->right = InsertElementIntoBST(root->right, newNode);
    }

    return root;
}



/******************************************************************************
  * Function    : printPreOrder
  * Description : prints the bst in from the root node to the left and then to the right
  * Parameters  :
  *
  * Returns     :
 *****************************************************************************/
void printBst(Parcel* root)
{
    if (root == NULL)
        return;

    // Visit Node

    printf("Country: %s , Weight: %d , Valuation: %f", 
		root->country, root->weight, root->valuation);

    // Traverse left subtree
    printBst(root->left);

    // Traverse right subtree
    printBst(root->right);


}


/******************************************************************************
  * Function    : searchCountry
  * Description : searches country in the bst and returns the node if found
  * Parameters  : Parcel* root, char country
  *
  * Returns     : retuns the node if found else returns NULL
 *****************************************************************************/
void searchCountry(Parcel* root, char* country) 
{
	printf("Searching for country: %s...\n", country);
    if (root == NULL) {
        return;
    }

    if (strcmp(root->country, country) == 0) {
        printf("Weight: %d, Valuation: %f", root->weight, root->valuation);
    }

    // Traverse left subtree
    searchCountry(root->left, country);

    // Traverse right subtree
    searchCountry(root->right, country);

	
}