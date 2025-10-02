#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<windows.h>

// Structure to represent a stationary item
struct StationaryItem {
    char name[100];
    int quantity,id;
    float price;
};

//Displaying the Animated title
void displaytitle()
{
    int i;
    char title[]=("\n\t\t\t :::::: Welcome to Stationary Management System :::::: \t\t\t\n");
    for(i=0;i<strlen(title);i++)
        {
            putchar(title[i]);
            Sleep(25); //25miliseconds
        }
}
// 1. Function to add a new item to the inventory
void addItem(struct StationaryItem inventory[], int *count) {
    if (*count < 100) {
        printf("Enter item id: ");
        scanf("%d", &inventory[*count].id);

        printf("Enter item name: ");
        scanf("%s", inventory[*count].name);

        printf("Enter quantity: ");
        scanf("%d", &inventory[*count].quantity);

        printf("Enter price: ");
        scanf("%f", &inventory[*count].price);

        (*count)++;
        printf("Item added successfully!\n");
    } else {
        printf("Inventory is full!\n");
    }
}

// 2. Function to remove an item from the inventory
void removeItem(struct StationaryItem inventory[], int *count) {
    if (*count > 0) {
        printf("Enter the id of the item to remove: ");
        int id;
        scanf("%d", &id);

        for (int i = 0; i < *count; i++) 
        {
            if(id==inventory[i].id)
            {
                for (int j = i; j < *count - 1; j++)
                {
                    inventory[j] = inventory[j + 1];
                }
                (*count)--;
                printf("Item removed successfully!\n");
                return;
            }
        }
        printf("Item not found!\n");
    } else {
        printf("Inventory is empty!\n");
    }
}

// 3. Function to search for an item by name
void searchItem(struct StationaryItem inventory[], int count) {
    int p=0;
    if (count > 0) 
    {
        printf("Enter the name of the item to search for: ");
        char itemName[100];
        scanf("%s", itemName);

        printf("Search Results:\n");
        for (int i = 0; i < count; i++) {
            if (strcmp(inventory[i].name, itemName) == 0) {
                // printf("| %-20s | %-10d | $%.2f    |\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
                 printf("+----------------------+---------------------+------------+\n");
                printf("|ID      | Item Name            | Quantity   | Price      |\n");
                printf("+----------------------+---------------------+------------+\n");
                printf("|%-4d    | %-20s | %-10d | %-9.2f |\n",inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
                printf("+----------------------+---------------------+------------+\n");
                p++;
            }
        }
        if(p==0)
            printf("Item not Found!\n");
    } 
    else {
        printf("Inventory is empty.!\n");
    }
}

// 4. Function to display the inventory in tabular form
void displayInventory(struct StationaryItem inventory[], int count) {
    if (count > 0) {
        printf("+----------------------+---------------------+------------+\n");
        printf("|ID      | Item Name            | Quantity   | Price      |\n");
        printf("+----------------------+---------------------+------------+\n");
        for (int i = 0; i < count; i++) {
            printf("|%-4d    | %-20s | %-10d | %-10.2f |\n",inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
        printf("+----------------------+---------------------+------------+\n");
    } else {
        printf("Inventory is empty!\n");
    }
}
// 5. Function to Update items.
void updateItem(struct StationaryItem inventory[], int count)
{
    int itemId;
    printf("\nEnter the ID of the item to update: ");
    scanf("%d", &itemId);
    getchar();

    for (int i = 0; i < count; i++)
    {
        if (inventory[i].id == itemId)
        {
            printf("Enter new details for the item:\n");
            printf("Name: ");
            scanf(" %s", inventory[i].name);
            printf("Price: ");
            scanf("%f", &inventory[i].price);
            printf("Quantity: ");
            scanf("%d", &inventory[i].quantity);
            printf("Item updated successfully.\n");
            return;
        }
    }       
    printf("Item with ID %d not found.\n", itemId);
}
// 6.Function to save inventory data to a file
void saveInventoryToFile(struct StationaryItem inventory[], int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d %s %d %.2f\n",inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
    fclose(file);
    printf("Inventory data saved to %s\n", filename);
}

// A. Function to load inventory data from a file
void loadInventoryFromFile(struct StationaryItem inventory[], int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        return;
    }

    *count = 0; // Reset the count

    while (*count < 100 && fscanf(file, "%d %s %d %f",&inventory[*count].id, inventory[*count].name, &inventory[*count].quantity, &inventory[*count].price) != EOF) {
        (*count)++;
    }

    fclose(file);
    printf("Inventory data loaded from %s\n", filename);
    return;
}

int main() {
    struct StationaryItem inventory[100];
    int itemCount = 0;
    int choice;
    const char *filename = "inventory.txt"; // File to store inventory data

    // Load inventory data from file if available
    loadInventoryFromFile(inventory, &itemCount, filename);
    displaytitle();
    do {
        printf("\t\t\t1. Add Item\n");
        printf("\t\t\t2. Remove Item\n");
        printf("\t\t\t3. Search Item\n");
        printf("\t\t\t4. Display Inventory\n");
        printf("\t\t\t5. Update Item\n");
        printf("\t\t\t6. Save Inventory to File\n");
        printf("\t\t\t7. Exit\n");
        printf("\t\t\tEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addItem(inventory, &itemCount);
                break;
            case 2:
                removeItem(inventory, &itemCount);
                break;
            case 3:
                searchItem(inventory, itemCount);
                break;
            case 4:
                displayInventory(inventory, itemCount);
                break;
            case 5:
                updateItem(inventory, itemCount);
                break;
            case 6:
                saveInventoryToFile(inventory, itemCount, filename);
                break;
            case 7:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 7);

    return 0;
}