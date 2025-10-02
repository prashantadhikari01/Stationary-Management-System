#include <iostream>
#include <fstream>
#include <cstring>
#include <windows.h>
#include <iomanip>

using namespace std;

const int MAX_ITEMS = 100;
const int NAME_LENGTH = 100;
const char *FILENAME = "inventory.txt";

// Structure to represent a stationary item
struct StationaryItem
{
    char name[NAME_LENGTH];
    int quantity, id;
    float price;
};

// Displaying the Animated title
void displayTitle()
{
    const char *title = "\n\t\t\t :::::: Welcome to Stationary Management System :::::: \t\t\t\n";
    for (int i = 0; i < strlen(title); i++)
    {
        putchar(title[i]);
        Sleep(25); // 25 milliseconds
    }
}

// 1. Function to add a new item to the inventory
void addItem(StationaryItem inventory[], int &count)
{
    if (count < MAX_ITEMS)
    {
        cout << "Enter item id: ";
        cin >> inventory[count].id;

        cout << "Enter item name: ";
        cin.ignore();
        cin.getline(inventory[count].name, NAME_LENGTH);

        cout << "Enter quantity: ";
        cin >> inventory[count].quantity;

        cout << "Enter price: ";
        cin >> inventory[count].price;

        count++;
        cout << "Item added successfully!" << endl;
    }
    else
    {
        cout << "Inventory is full!" << endl;
    }
}

// 2. Function to remove an item from the inventory
void removeItem(StationaryItem inventory[], int &count)
{
    if (count > 0)
    {
        cout << "Enter the id of the item to remove: ";
        int id;
        cin >> id;

        for (int i = 0; i < count; i++)
        {
            if (id == inventory[i].id)
            {
                for (int j = i; j < count - 1; j++)
                {
                    inventory[j] = inventory[j + 1];
                }
                count--;
                cout << "Item removed successfully!" << endl;
                return;
            }
        }
        cout << "Item not found!" << endl;
    }
    else
    {
        cout << "Inventory is empty!" << endl;
    }
}

// 3. Function to search for an item by name
void searchItem(StationaryItem inventory[], int count)
{
    if (count > 0)
    {
        cout << "Enter the name of the item to search for: ";
        char itemName[NAME_LENGTH];
        cin.ignore();
        cin.getline(itemName, NAME_LENGTH);

        bool found = false;
        cout << "Search Results:" << endl;
        cout << "+--------+----------------------+------------+-----------+" << endl;
        cout << "| ID     | Item Name            | Quantity   | Price     |" << endl;
        cout << "+--------+----------------------+------------+-----------+" << endl;
        for (int i = 0; i < count; i++)
        {
            if (strcmp(inventory[i].name, itemName) == 0)
            {
                cout << "| " << setw(6) << inventory[i].id
                     << " | " << setw(20) << left << inventory[i].name
                     << " | " << setw(10) << inventory[i].quantity
                     << " | " << setw(9) << fixed << setprecision(2) << inventory[i].price << " |" << endl;
                found = true;
            }
        }
        cout << "+--------+----------------------+------------+-----------+" << endl;
        if (!found)
        {
            cout << "Item not found!" << endl;
        }
    }
    else
    {
        cout << "Inventory is empty!" << endl;
    }
}

// 4. Function to display the inventory in tabular form
void displayInventory(StationaryItem inventory[], int count)
{
    if (count > 0)
    {
        cout << "+--------+------------------------+------------+-----------+" << endl;
        cout << "| ID     | Item Name              | Quantity   | Price     |" << endl;
        cout << "+--------+------------------------+------------+-----------+" << endl;
        for (int i = 0; i < count; i++)
        {
            cout << "| " << setw(6) << inventory[i].id
                 << " | " << setw(22) << left << inventory[i].name
                 << " | " << setw(8) << inventory[i].quantity
                 << " | " << setw(11) << fixed << setprecision(2) << inventory[i].price << " |" << endl;
        }
        cout << "+--------+------------------------+------------+-----------+" << endl;
    }
    else
    {
        cout << "Inventory is empty!" << endl;
    }
}

// 5. Function to update items
void updateItem(StationaryItem inventory[], int count)
{
    cout << "Enter the ID of the item to update: ";
    int itemId;
    cin >> itemId;
    cin.ignore();

    for (int i = 0; i < count; i++)
    {
        if (inventory[i].id == itemId)
        {
            cout << "Enter new details for the item:\n";
            cout << "Name: ";
            cin.getline(inventory[i].name, NAME_LENGTH);
            cout << "Price: ";
            cin >> inventory[i].price;
            cout << "Quantity: ";
            cin >> inventory[i].quantity;

            cout << "Item updated successfully!" << endl;
            return;
        }
    }
    cout << "Item with ID " << itemId << " not found." << endl;
}

// 6. Function to save inventory data to a file
void saveInventoryToFile(StationaryItem inventory[], int count, const char *filename)
{
    ofstream file(filename);
    if (!file)
    {
        cout << "Error opening file for writing." << endl;
        return;
    }

    for (int i = 0; i < count; i++)
    {
        file << inventory[i].id << " " << inventory[i].name << " " << inventory[i].quantity << " " << inventory[i].price << endl;
    }
    file.close();
    cout << "Inventory data saved to " << filename << endl;
}

// A. Function to load inventory data from a file
void loadInventoryFromFile(StationaryItem inventory[], int &count, const char *filename)
{
    ifstream file(filename);
    if (!file)
    {
        cout << "Error opening file for reading." << endl;
        return;
    }

    count = 0; // Reset the count

    while (count < MAX_ITEMS && file >> inventory[count].id >> inventory[count].name >> inventory[count].quantity >> inventory[count].price)
    {
        count++;
    }

    file.close();
    cout << "Inventory data loaded from " << filename << endl;
}

int main()
{
    StationaryItem inventory[MAX_ITEMS];
    int itemCount = 0;
    int choice;

    // Load inventory data from file if available
    loadInventoryFromFile(inventory, itemCount, FILENAME);
    displayTitle();
    do
    {
        cout << "\t\t\t1. Add Item\n";
        cout << "\t\t\t2. Remove Item\n";
        cout << "\t\t\t3. Search Item\n";
        cout << "\t\t\t4. Display Inventory\n";
        cout << "\t\t\t5. Update Item\n";
        cout << "\t\t\t6. Save Inventory to File\n";
        cout << "\t\t\t7. Exit\n";
        cout << "\t\t\tEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addItem(inventory, itemCount);
                break;
            case 2:
                removeItem(inventory, itemCount);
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
                saveInventoryToFile(inventory, itemCount, FILENAME);
                break;
            case 7:
                cout << "Exiting program." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    } while (choice != 7);

    return 0;
}