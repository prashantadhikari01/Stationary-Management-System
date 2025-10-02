#include <iostream>
#include <fstream>
#include <cstring>
#include <windows.h>
#include <iomanip>

using namespace std;

const int MAX_ITEMS = 100;
const int NAME_LENGTH = 100;
const char *FILENAME = "inventory.txt";

// Base class for Item
class Item {
protected:
    int id;
    char name[NAME_LENGTH];
    int quantity;
    float price;

public:
    Item() : id(0), quantity(0), price(0.0) {
        strcpy(name, "");
    }

    Item(int id, const char* name, int quantity, float price) : id(id), quantity(quantity), price(price) {
        strcpy(this->name, name);
    }

    int getId() const { return id; }
    const char* getName() const { return name; }
    int getQuantity() const { return quantity; }
    float getPrice() const { return price; }

    void setName(const char* newName) { strcpy(name, newName); }
    void setQuantity(int newQuantity) { quantity = newQuantity; }
    void setPrice(float newPrice) { price = newPrice; }

    void display() const {
        cout << "| " << setw(6) << id
             << " | " << setw(22) << left << name
             << " | " << setw(8) << quantity
             << " | " << setw(11) << fixed << setprecision(2) << price << " |" << endl;
    }
};

// Derived class for StationaryItem
class StationaryItem : public Item {
public:
    StationaryItem() : Item() {}

    StationaryItem(int id, const char* name, int quantity, float price) : Item(id, name, quantity, price) {}
};

// Class to manage inventory
class InventoryManager {
private:
    StationaryItem inventory[MAX_ITEMS];
    int itemCount;

    void displayTitle() const {
        const char *title = "\n\t\t\t :::::: Welcome to Stationary Management System :::::: \t\t\t\n";
        for (int i = 0; i < strlen(title); i++) {
            putchar(title[i]);
            Sleep(25); // 25 milliseconds
        }
    }

public:
    InventoryManager() : itemCount(0) {
        loadInventoryFromFile(FILENAME);
    }

    void addItem() {
        if (itemCount < MAX_ITEMS) {
            int id, quantity;
            float price;
            char name[NAME_LENGTH];

            cout << "Enter item id: ";
            cin >> id;

            cout << "Enter item name: ";
            cin.ignore();
            cin.getline(name, NAME_LENGTH);

            cout << "Enter quantity: ";
            cin >> quantity;

            cout << "Enter price: ";
            cin >> price;

            inventory[itemCount++] = StationaryItem(id, name, quantity, price);
            cout << "Item added successfully!" << endl;
        } else {
            cout << "Inventory is full!" << endl;
        }
    }

    void removeItem() {
        if (itemCount > 0) {
            cout << "Enter the id of the item to remove: ";
            int id;
            cin >> id;

            for (int i = 0; i < itemCount; i++) {
                if (id == inventory[i].getId()) {
                    for (int j = i; j < itemCount - 1; j++) {
                        inventory[j] = inventory[j + 1];
                    }
                    itemCount--;
                    cout << "Item removed successfully!" << endl;
                    return;
                }
            }
            cout << "Item not found!" << endl;
        } else {
            cout << "Inventory is empty!" << endl;
        }
    }

    void searchItem() const {
        if (itemCount > 0) {
            cout << "Enter the name of the item to search for: ";
            char itemName[NAME_LENGTH];
            cin.ignore();
            cin.getline(itemName, NAME_LENGTH);

            bool found = false;
            cout << "Search Results:" << endl;
            cout << "+--------+----------------------+-----------+-----------+" << endl;
            cout << "| ID     | Item Name            | Quantity  | Price     |" << endl;
            cout << "+--------+----------------------+-----------+-----------+" << endl;
            for (int i = 0; i < itemCount; i++) {
                if (strcmp(inventory[i].getName(), itemName) == 0) {
                    inventory[i].display();
                    found = true;
                }
            }
            cout << "+--------+----------------------+-----------+-----------+" << endl;
            if (!found) {
                cout << "Item not found!" << endl;
            }
        } else {
            cout << "Inventory is empty!" << endl;
        }
    }

    void displayInventory() const {
        if (itemCount > 0) {
            cout << "+--------+------------------------+------------+-----------+" << endl;
            cout << "| ID     | Item Name              | Quantity   | Price     |" << endl;
            cout << "+--------+------------------------+------------+-----------+" << endl;
            for (int i = 0; i < itemCount; i++) {
                inventory[i].display();
            }
            cout << "+--------+------------------------+------------+-----------+" << endl;
        } else {
            cout << "Inventory is empty!" << endl;
        }
    }

    void updateItem() {
        cout << "Enter the ID of the item to update: ";
        int itemId;
        cin >> itemId;
        cin.ignore();

        for (int i = 0; i < itemCount; i++) {
            if (inventory[i].getId() == itemId) {
                char name[NAME_LENGTH];
                float price;
                int quantity;

                cout << "Enter new details for the item:\n";
                cout << "Name: ";
                cin.getline(name, NAME_LENGTH);
                cout << "Price: ";
                cin >> price;
                cout << "Quantity: ";
                cin >> quantity;

                inventory[i].setName(name);
                inventory[i].setPrice(price);
                inventory[i].setQuantity(quantity);

                cout << "Item updated successfully!" << endl;
                return;
            }
        }
        cout << "Item with ID " << itemId << " not found." << endl;
    }

    void saveInventoryToFile(const char* filename) const {
        ofstream file(filename);
        if (!file) {
            cout << "Error opening file for writing." << endl;
            return;
        }

        for (int i = 0; i < itemCount; i++) {
            file << inventory[i].getId() << " " << inventory[i].getName() << " "
                 << inventory[i].getQuantity() << " " << inventory[i].getPrice() << endl;
        }
        file.close();
        cout << "Inventory data saved to " << filename << endl;
    }

    void loadInventoryFromFile(const char* filename) {
        ifstream file(filename);
        if (!file) {
            cout << "Error opening file for reading." << endl;
            return;
        }

        itemCount = 0; // Reset the count

        int id, quantity;
        float price;
        char name[NAME_LENGTH];

        while (itemCount < MAX_ITEMS && file >> id >> name >> quantity >> price) {
            inventory[itemCount++] = StationaryItem(id, name, quantity, price);
        }

        file.close();
        cout << "Inventory data loaded from " << filename << endl;
    }

    void run() {
        displayTitle();
        int choice;
        do {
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
                    addItem();
                    break;
                case 2:
                    removeItem();
                    break;
                case 3:
                    searchItem();
                    break;
                case 4:
                    displayInventory();
                    break;
                case 5:
                    updateItem();
                    break;
                case 6:
                    saveInventoryToFile(FILENAME);
                    break;
                case 7:
                    cout << "Exiting program." << endl;
                    break;
                default:
                    cout << "Invalid choice. Please try again." << endl;
                    break;
            }
        } while (choice != 7);
    }
};

int main() {
    InventoryManager manager;
    manager.run();
    return 0;
}
