/* File Name : bst.c
 * Group Project: Product and Courier Management System
 * Course : SENG1050 - DATA STRUCTURES
 * Description : contains functions related to binary tree search
 *
 * Author : Muhammed Ammar and Ayomide Akinyimika
 * Date : 11 December 2026
 *****************************************************************************/

#include "header.h"

 /******************************************************************************
  * Function : InitializeNode
  * Description : initializes the node with the given values
  * Parameters : char* country, int weight, float valuation
  *
  * Returns : newNode
  *****************************************************************************/
Parcel* InitializeNode(char* country, int weight, float valuation)
{
    Parcel* newNode = malloc(sizeof(Parcel));

    if (newNode == NULL)
    {
        printf("No Memory!\n");
        exit(EXIT_FAILURE);
    }

    // Dynamically allocate memory for the country name
    newNode->country = malloc(strlen(country) + 1);

    if (newNode->country == NULL)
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
 * Function : insertNode
 * Description : inserts a node into the BST based on weight
 * Parameters : Parcel* root, Parcel* newNode
 *
 * Returns : root of the BST
 *****************************************************************************/
Parcel* insertNode(Parcel* root, Parcel* newNode)
{
    if (root == NULL)
    {
        return newNode;
    }

    // Insert smaller weights into the left subtree
    if (newNode->weight < root->weight)
    {
        root->left = insertNode(root->left, newNode);
    }

    // Insert greater or equal weights into the right subtree
    else if (newNode->weight >= root->weight)
    {
        root->right = insertNode(root->right, newNode);
    }

    return root;
}

/******************************************************************************
 * Function : printBst
 * Description : prints the BST using preorder traversal
 * Parameters : Parcel* root
 *
 * Returns : void
 *****************************************************************************/
void printBst(Parcel* root)
{
    if (root == NULL)
    {
        return;
    }

    // Visit current node
    printf("Country: %s, Weight: %d, Valuation: %.2f\n",
        root->country,
        root->weight,
        root->valuation);

    // Traverse left subtree
    printBst(root->left);

    // Traverse right subtree
    printBst(root->right);
}

/******************************************************************************
 * Function : searchCountry
 * Description : searches for parcels belonging to a country
 * Parameters : Parcel* root, char* country
 *
 * Returns : void
 *****************************************************************************/
void searchCountry(Parcel* root, char* country)
{
    if (root == NULL)
    {
        return;
    }

    if (strcmp(root->country, country) == 0)
    {
        printf("Weight: %d, Valuation: %.2f\n",
            root->weight,
            root->valuation);
    }

    // Traverse left subtree
    searchCountry(root->left, country);

    // Traverse right subtree
    searchCountry(root->right, country);
}

/******************************************************************************
 * Function : calculateTotals
 * Description : calculates the total weight and valuation
 *               of all parcels belonging to a country
 * Parameters : Parcel* root, char* country,
 *              int* totalWeight, float* totalValue
 *
 * Returns : void
 *****************************************************************************/
void calculateTotals(Parcel* root, char* country,
    int* totalWeight, float* totalValue)
{
    if (root == NULL)
    {
        return;
    }

    // Check if the parcel belongs to the requested country
    if (strcmp(root->country, country) == 0)
    {
        *totalWeight += root->weight;
        *totalValue += root->valuation;
    }

    // Search the left subtree
    calculateTotals(root->left, country,
        totalWeight, totalValue);

    // Search the right subtree
    calculateTotals(root->right, country,
        totalWeight, totalValue);
}
/******************************************************************************
 * Function : findCheapest
 * Description : finds the cheapest parcel for a selected country
 * Parameters : Parcel* root, char* country
 * Returns : pointer to cheapest parcel, or NULL
 *****************************************************************************/
Parcel* findCheapest(Parcel* root, char* country)
{
    if (root == NULL)
    {
        return NULL;
    }

    Parcel* cheapest = NULL;

    // Check current parcel
    if (strcmp(root->country, country) == 0)
    {
        cheapest = root;
    }

    // Search left subtree
    Parcel* left = findCheapest(root->left, country);

    if (left != NULL &&
        (cheapest == NULL ||
            left->valuation < cheapest->valuation))
    {
        cheapest = left;
    }

    // Search right subtree
    Parcel* right = findCheapest(root->right, country);

    if (right != NULL &&
        (cheapest == NULL ||
            right->valuation < cheapest->valuation))
    {
        cheapest = right;
    }

    return cheapest;
}

/******************************************************************************
 * Function : findMostExpensive
 * Description : finds the most expensive parcel for a country
 * Parameters : Parcel* root, char* country
 * Returns : pointer to most expensive parcel, or NULL
 *****************************************************************************/
Parcel* findMostExpensive(Parcel* root, char* country)
{
    if (root == NULL)
    {
        return NULL;
    }

    Parcel* mostExpensive = NULL;

    // Check current parcel
    if (strcmp(root->country, country) == 0)
    {
        mostExpensive = root;
    }

    // Search left subtree
    Parcel* left = findMostExpensive(root->left, country);

    if (left != NULL &&
        (mostExpensive == NULL ||
            left->valuation > mostExpensive->valuation))
    {
        mostExpensive = left;
    }

    // Search right subtree
    Parcel* right = findMostExpensive(root->right, country);

    if (right != NULL &&
        (mostExpensive == NULL ||
            right->valuation > mostExpensive->valuation))
    {
        mostExpensive = right;
    }

    return mostExpensive;
}

/******************************************************************************
 * Function : freeTree
 * Description : frees all dynamically allocated memory in the BST
 * Parameters : Parcel* root
 * Returns : void
 *****************************************************************************/
void freeTree(Parcel* root)
{
    if (root == NULL)
    {
        return;
    }

    // Free the left subtree
    freeTree(root->left);

    // Free the right subtree
    freeTree(root->right);

    // Free dynamically allocated country name
    free(root->country);

    // Free the parcel node
    free(root);
}

/******************************************************************************
 * Function : findLightest
 * Description : finds the lightest parcel for a selected country
 * Parameters : Parcel* root, char* country
 * Returns : pointer to lightest parcel or NULL
 *****************************************************************************/
Parcel* findLightest(Parcel* root, char* country)
{
    if (root == NULL)
    {
        return NULL;
    }

    Parcel* lightest = NULL;

    if (strcmp(root->country, country) == 0)
    {
        lightest = root;
    }

    Parcel* left = findLightest(root->left, country);

    if (left != NULL &&
        (lightest == NULL || left->weight < lightest->weight))
    {
        lightest = left;
    }

    Parcel* right = findLightest(root->right, country);

    if (right != NULL &&
        (lightest == NULL || right->weight < lightest->weight))
    {
        lightest = right;
    }

    return lightest;
}

/******************************************************************************
 * Function : findHeaviest
 * Description : finds the heaviest parcel for a selected country
 * Parameters : Parcel* root, char* country
 * Returns : pointer to heaviest parcel or NULL
 *****************************************************************************/
Parcel* findHeaviest(Parcel* root, char* country)
{
    if (root == NULL)
    {
        return NULL;
    }

    Parcel* heaviest = NULL;

    if (strcmp(root->country, country) == 0)
    {
        heaviest = root;
    }

    Parcel* left = findHeaviest(root->left, country);

    if (left != NULL &&
        (heaviest == NULL || left->weight > heaviest->weight))
    {
        heaviest = left;
    }

    Parcel* right = findHeaviest(root->right, country);

    if (right != NULL &&
        (heaviest == NULL || right->weight > heaviest->weight))
    {
        heaviest = right;
    }

    return heaviest;
}

/******************************************************************************
 * Function : searchByWeight
 * Description : displays parcels above or below a specified weight
 *               for a selected country
 * Parameters : root, country, weight, higher
 * Returns : number of matching parcels
 *****************************************************************************/
int searchByWeight(Parcel* root, char* country,
    int weight, bool higher)
{
    if (root == NULL)
    {
        return 0;
    }

    int count = 0;

    // Check current parcel
    if (strcmp(root->country, country) == 0)
    {
        if ((higher && root->weight > weight) ||
            (!higher && root->weight < weight))
        {
            printf("Weight: %d, Valuation: %.2f\n",
                root->weight, root->valuation);

            count++;
        }
    }

    // Search left subtree
    count += searchByWeight(root->left, country,
        weight, higher);

    // Search right subtree
    count += searchByWeight(root->right, country,
        weight, higher);

    return count;
}