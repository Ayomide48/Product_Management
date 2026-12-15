/* File Name : main.c
 * Group Project: Product and Courier Management System
 * Course : SENG1050 - DATA STRUCTURES
 * Description : USE TREE DATA STRUCTURE TO MANAGE VARIOUS
 * PRODUCT AND DISPLAY OUTPUT BASED ON SPECIFIC REQUIREMENTS
 *
 * Author : Muhammed Ammar and Ayomide Akinyimika
 * Date : 11 December 2026
 *****************************************************************************/

#include "header.h"

 /******************************************************************************
  * Function : printMenu
  * Description : prints the menu for the user to see
  * Parameters :
  *
  * Returns :
  *****************************************************************************/
void printMenu()
{
    printf(
        "Choose One option (1-6):\n"
        "1. Enter country name and display all the parcels details:\n"
        "2. Enter country and weight pair:\n"
        "3. Display the total parcel load and valuation for the country:\n"
        "4. Enter the country name and display cheapest and most expensive parcel's details\n"
        "5. Enter the country name and display lightest and heaviest parcel for the country\n"
        "6. Exit the application.\n"
    );
}

/******************************************************************************
 * Function : loadParcels
 * Description : reads parcel data from couriers.txt and inserts
 *               the parcels into a Binary Search Tree
 * Parameters : none
 *
 * Returns : root of the BST
 *****************************************************************************/
 /******************************************************************************
  * Function : loadParcels
  * Description : reads parcel data and inserts parcels into
  *               the correct hash table bucket
  * Parameters : Parcel* hashTable[]
  * Returns : number of parcels loaded
  *****************************************************************************/
int loadParcels(Parcel* hashTable[])
{
    FILE* file = fopen("couriers.txt", "r");

    if (file == NULL)
    {
        printf("Error: Cannot open couriers.txt\n");
        return -1;
    }

    char country[100];
    int weight;
    float valuation;
    int count = 0;

    while (fscanf(file, " %99[^,],%d,%f",
        country, &weight, &valuation) == 3)
    {
        Parcel* newNode = InitializeNode(
            country, weight, valuation);

        if (newNode == NULL)
        {
            fclose(file);
            return -1;
        }

        unsigned long index =
            createHash((unsigned char*)country);

        hashTable[index] =
            insertNode(hashTable[index], newNode);

        count++;
    }

    fclose(file);

    return count;
}

/******************************************************************************
 * Function : main
 * Description : displays menu and processes user selection
 * Parameters : none
 *
 * Returns : 0 on successful execution
 *****************************************************************************/
int main(void)
{
    int choice;
    char country[100];

    // Create 127 hash table buckets
    Parcel* hashTable[HASHTABLE_SIZE];

    // Initialize all buckets to NULL
    initializeHashTable(hashTable);

    // Load all parcels into the hash table
    int count = loadParcels(hashTable);

    if (count <= 0)
    {
        printf("Error: No parcels were loaded.\n");

        for (int i = 0; i < HASHTABLE_SIZE; i++)
        {
            freeTree(hashTable[i]);
        }

        return 1;
    }

    printf("Successfully loaded %d parcels.\n", count);

    printf("--------- Welcome ---------\n");

    do
    {
        printMenu();

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");

            int c;
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }

            choice = 0;
            continue;
        }
    if (choice == 1)
    {
        printf("\nEnter country name: ");
        scanf(" %99[^\n]", country);

        unsigned long index =
            createHash((unsigned char*)country);

        Parcel* root = hashTable[index];

        printf("\nParcels for %s:\n", country);

        searchCountry(root, country);
    }
    else if (choice == 2)
    {
        int weight;
        int direction;

        printf("\nEnter country name: ");
        scanf(" %99[^\n]", country);

        printf("Enter weight: ");
        scanf("%d", &weight);

        printf("\nChoose search direction:\n");
        printf("1. Parcels heavier than %d\n", weight);
        printf("2. Parcels lighter than %d\n", weight);
        printf("Enter choice: ");
        scanf("%d", &direction);

        if (direction != 1 && direction != 2)
        {
            printf("Invalid direction selected.\n");
        }
        else
        {
            unsigned long index =
                createHash((unsigned char*)country);

            Parcel* root = hashTable[index];

            bool higher = (direction == 1);

            int matches = searchByWeight(
                root, country, weight, higher);

            if (matches == 0)
            {
                printf("\nNo matching parcels found.\n");
            }
            else
            {
                printf("\nTotal matching parcels: %d\n", matches);
            }
        }
    }

    else if (choice == 3)
    {
        int totalWeight = 0;
        float totalValue = 0.0f;

        printf("Enter country name: ");
        scanf(" %99[^\n]", country);

        unsigned long index = createHash((unsigned char*)country);

        Parcel* root = hashTable[index];

        calculateTotals(root, country,
            &totalWeight, &totalValue);

        printf("\nCountry: %s\n", country);
        printf("Total Weight: %d\n", totalWeight);
        printf("Total Valuation: %.2f\n", totalValue);
        
    }
    else if (choice == 4)
    {
        char country[100];

        printf("\nEnter country name: ");
        scanf(" %99[^\n]", country);

        unsigned long index = createHash((unsigned char*)country);

        Parcel* root = hashTable[index];


        Parcel* cheapest = findCheapest(root, country);
        Parcel* expensive = findMostExpensive(root, country);

        if (cheapest == NULL || expensive == NULL)
        {
            printf("\nNo parcels found for %s.\n", country);
        }
        else
        {
            printf("\nCountry: %s\n", country);

            printf("\nCheapest Parcel:\n");
            printf("Weight: %d\n", cheapest->weight);
            printf("Valuation: %.2f\n", cheapest->valuation);

            printf("\nMost Expensive Parcel:\n");
            printf("Weight: %d\n", expensive->weight);
            printf("Valuation: %.2f\n", expensive->valuation);
        }

    }
    else if (choice == 5)
    {
        printf("\nEnter country name: ");
        scanf(" %99[^\n]", country);

        // Find the correct hash table bucket
        unsigned long index =
            createHash((unsigned char*)country);

        Parcel* root = hashTable[index];

        // Find lightest and heaviest parcels
        Parcel* lightest = findLightest(root, country);
        Parcel* heaviest = findHeaviest(root, country);

        if (lightest == NULL || heaviest == NULL)
        {
            printf("\nNo parcels found for %s.\n", country);
        }
        else
        {
            printf("\nCountry: %s\n", country);

            printf("\nLightest Parcel:\n");
            printf("Weight: %d\n", lightest->weight);
            printf("Valuation: %.2f\n", lightest->valuation);

            printf("\nHeaviest Parcel:\n");
            printf("Weight: %d\n", heaviest->weight);
            printf("Valuation: %.2f\n", heaviest->valuation);
        }
    }

    else if (choice == 6)
    {
        printf("\nExiting application. Goodbye!\n");
    }
    else
    {
        printf("\nInvalid option. Please choose 1-6.\n");
    }

} while (choice != 6);

// Free memory allocated for all BSTs
    for (int i = 0; i < HASHTABLE_SIZE; i++)
    {
    freeTree(hashTable[i]);
    }

return 0;
}