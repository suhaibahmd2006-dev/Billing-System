#include<iostream>
#include<iomanip>
#include<string>
#include<limits>
#include<fstream>

using namespace std;
const int MAX_PRODUCTS = 100;

struct product {
    int Id;
    string Item;
    float price;
    int Quantity;

    // Function to read product details
    void input() {
        cout << "\n-------Add New Stock Product-------\n";
        cout << "Enter Product ID: ";
        while (!(cin >> Id)) {
            cout << "Invalid ID. Enter number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Product Name: ";
        getline(cin, Item);
        cout << "Enter Product Price: ";
        while (!(cin >> price)) {
            cout << "Invalid Price. Enter number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Enter Stock Quantity to Add: ";
        while (!(cin >> Quantity)) {
            cout << "Invalid Quantity. Enter number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    // Function to display product details for bills)
    void display(int qty_to_show = -1) const {
        int qty = (qty_to_show != -1) ? qty_to_show : Quantity;
        float total = price * qty;

        cout << setw(10) << Id
            << setw(20) << Item
            << setw(10) << price
            << setw(10) << qty
            << setw(15) << total << endl;
    }

    // Function to get the total cost
    float getTotal(int qty_to_show = -1) const {
        int qty = (qty_to_show != -1) ? qty_to_show : Quantity;
        return price * qty;
    }
};

// GLOBAL ARRAYS
product INVENTORY[MAX_PRODUCTS];
int inventoryCount = 0;

product LAST_BILL[MAX_PRODUCTS];
int billCount = 0;

// Function Prototypes
void loadInventoryFromFile();
void saveInventoryToFile();
void loadLastBillFromFile();
void saveLastBillToFile();
void manageStock();
void displayStockReport();
void placeOrder();
void displayLastBill(const string& filename);


// File Operations

void loadInventoryFromFile() {
    ifstream file("inventory.txt");

    // Read data fields.
    int i = 0;
    while (file >> INVENTORY[i].Id >> quoted(INVENTORY[i].Item) >> INVENTORY[i].price >> INVENTORY[i].Quantity && i < MAX_PRODUCTS) {
        i++;
    }

    inventoryCount = i;
    file.close();
}

void saveInventoryToFile() {
    ofstream file("inventory.txt");

    // Write data fields separated by spaces.
    for (int i = 0; i < inventoryCount; i++) {
        file << INVENTORY[i].Id << " "
            << quoted(INVENTORY[i].Item) << " "
            << INVENTORY[i].price << " "
            << INVENTORY[i].Quantity << "\n";
    }
    file.close();
}

// Load the last bill data from a file
void loadLastBillFromFile() {
    ifstream file("LastBillData.txt");

    // Read billCount first. If the file is missing/empty, this read will fail.
    if (!(file >> billCount)) {
        billCount = 0;
        file.close();
        return;
    }

    // Read remaining bill items
    int i = 0;
    while (file >> LAST_BILL[i].Id >> quoted(LAST_BILL[i].Item) >> LAST_BILL[i].price >> LAST_BILL[i].Quantity && i < billCount) {
        i++;
    }
    billCount = i;
    file.close();
}

// Save the last bill data to a simple internal file
void saveLastBillToFile() {
    ofstream file("LastBillData.txt");

    // Write billCount first, so we know how many items to read later
    file << billCount << "\n";

    // Write bill items
    for (int i = 0; i < billCount; i++) {
        file << LAST_BILL[i].Id << " "
            << quoted(LAST_BILL[i].Item) << " "
            << LAST_BILL[i].price << " "
            << LAST_BILL[i].Quantity << "\n";
    }
    file.close();
}


//  Stock Management
void manageStock() {
    product new_product;
    new_product.input();

    // Check if product ID already exists
    int foundIndex = -1;
    for (int i = 0; i < inventoryCount; i++) {
        if (INVENTORY[i].Id == new_product.Id) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex != -1) {
        // Checking existing ID
        if (INVENTORY[foundIndex].Quantity > 0) {
            cout << "\nError: Product ID " << new_product.Id
                << " already has stock (" << INVENTORY[foundIndex].Quantity
                << "). Stock cannot be added until current quantity reaches 0.\n";
        }
        else {
            INVENTORY[foundIndex].Quantity = new_product.Quantity;
            INVENTORY[foundIndex].Item = new_product.Item;
            INVENTORY[foundIndex].price = new_product.price;
            cout << "Stock reset and updated for Product ID " << new_product.Id << ". New quantity: " << INVENTORY[foundIndex].Quantity << endl;
        }
    }
    else {
        // ID not found
        if (inventoryCount >= MAX_PRODUCTS) {
            cout << "Maximum product limit reached. Cannot add new unique items.\n";
            return;
        }
        INVENTORY[inventoryCount] = new_product;
        inventoryCount++;
        cout << "New Product added to inventory.\n";
    }

    saveInventoryToFile();
}

//Stock Report
void displayStockReport() {
    if (inventoryCount == 0) {
        cout << "\nInventory is currently empty.\n";
        return;
    }

    cout << "\n==================================================================\n";
    cout << "                         STOCK REPORT\n";
    cout << "==================================================================\n";
    cout << setw(10) << "Id" << setw(20) << "Name" << setw(10) << "Price" << setw(10) << "Stock" << setw(15) << "Value" << endl;
    cout << "------------------------------------------------------------------\n";

    float total_value = 0;
    for (int i = 0; i < inventoryCount; i++) {
        INVENTORY[i].display();
        total_value += INVENTORY[i].getTotal();
    }
    cout << "------------------------------------------------------------------\n";
    cout << right << setw(55) << "Total Inventory Value: RS " << total_value << endl;
}

//  Place Order
void placeOrder() {

    billCount = 0;

    int orderId, orderQty;
    char cont = 'y';

    cout << "\nStart New Customer Order\n";

    while ((cont == 'y' || cont == 'Y') && billCount < MAX_PRODUCTS) {

        cout << "\nEnter Product ID to add to order (or 0 to finish): ";
        if (!(cin >> orderId)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (orderId == 0) break;

        // Find the product in inventory
        int inventoryIndex = -1;
        for (int i = 0; i < inventoryCount; ++i) {
            if (INVENTORY[i].Id == orderId) {
                inventoryIndex = i;
                break;
            }
        }

        if (inventoryIndex == -1) {
            cout << "Product ID " << orderId << " not found in stock.\n";
            continue;
        }

        cout << "Current Stock of " << INVENTORY[inventoryIndex].Item << ": " << INVENTORY[inventoryIndex].Quantity << endl;
        cout << "Enter Quantity for " << INVENTORY[inventoryIndex].Item << ": ";

        if (!(cin >> orderQty)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // Check Stock and Deduct
        if (orderQty > 0 && orderQty <= INVENTORY[inventoryIndex].Quantity) {
            INVENTORY[inventoryIndex].Quantity -= orderQty;

            LAST_BILL[billCount] = INVENTORY[inventoryIndex];
            LAST_BILL[billCount].Quantity = orderQty;
            billCount++;

            cout << "Added " << orderQty << " of " << INVENTORY[inventoryIndex].Item << " to the bill.\n";
        }
        else if (orderQty > INVENTORY[inventoryIndex].Quantity) {
            cout << "Error: Only " << INVENTORY[inventoryIndex].Quantity << " in stock. Cannot fulfill order of " << orderQty << ".\n";
        }
        else {
            cout << "Quantity must be positive.\n";
        }

        cout << "\nAdd another item (y/n)? ";
        cin >> cont;
    }

    // Save updated inventory to file after the order is complete
    if (billCount > 0) {
        saveInventoryToFile();
        saveLastBillToFile();
        displayLastBill("LastCustomerBill.txt");
    }
    else {
        cout << "\nOrder cancelled or empty.\n";
    }
}

//  Display and Save Final Bill
void displayLastBill(const string& filename) {
    if (billCount == 0) {
        cout << "\nNo items in the last bill to display.\n";
        return;
    }

    ofstream billFile(filename);
    float totalbill = 0;

    cout << "\n==================================================================\n";
    cout << "                         BILL\n";
    cout << "==================================================================\n";
    cout << setw(10) << "Id" << setw(20) << "Name" << setw(10) << "Price" << setw(10) << "Qty" << setw(15) << "Total" << endl;
    cout << "------------------------------------------------------------------\n";

    // File Output
    billFile << "Grocery Store Bill\n";
    billFile << setw(10) << "Id" << setw(20) << "Name" << setw(10) << "Price" << setw(10) << "Qty" << setw(15) << "Total" << endl;
    billFile << "------------------------------------------------------------------\n";

    for (int i = 0; i < billCount; i++) {
        LAST_BILL[i].display();

        billFile << setw(10) << LAST_BILL[i].Id << " "
            << quoted(LAST_BILL[i].Item) << " "
            << setw(10) << LAST_BILL[i].price << " "
            << setw(10) << LAST_BILL[i].Quantity << " "
            << setw(15) << LAST_BILL[i].getTotal() << "\n";
        totalbill += LAST_BILL[i].getTotal();
    }
    cout << "------------------------------------------------------------------\n";
    cout << right << setw(55) << "Total Bill: RS " << totalbill << endl;

    billFile << "------------------------------------------------------------------\n";
    billFile << right << setw(55) << "Total Bill: RS " << totalbill << endl;
    billFile.close();
}


int main() {
    // Load existing inventory and last bill data at startup
    loadInventoryFromFile();
    loadLastBillFromFile();

    int choice;
    do
    {
        cout << "\n=================================\n";
        cout << "Welcome To Grocery Store Management\n";
        cout << "=================================\n";
        cout << "1. Add Store Stock\n";
        cout << "2. Place An Order\n";
        cout << "3. Display Stock Report\n";
        cout << "4. Display Last Bill\n";
        cout << "5. Exit\n";
        cout << "Enter Your Choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1:
            manageStock();
            break;

        case 2:
            placeOrder();
            break;

        case 3:
            displayStockReport();
            break;

        case 4:
            displayLastBill("LastCustomerBill.txt");
            break;

        case 5:
            saveInventoryToFile();
            cout << "Thank You, Goodbye. \n";
            break;

        default:
            cout << "Invalid Choice! Try Again.\n";
        }
    } while (choice != 5);

    return 0;
}
