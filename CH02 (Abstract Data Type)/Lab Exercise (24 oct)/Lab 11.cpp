//Lab 11

//ADIB ASHMAN BIN HAMIDI A25CS0172
//MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092


#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Inventory {
private:
    string itemName;
    string itemCode;
    float itemPrice;
    int qtyInStock;
    float totalEarned;

public:
    // Constructor
    Inventory() {
        itemName = "";
        itemCode = "";
        itemPrice = 0.0f;
        qtyInStock = 0;
        totalEarned = 0.0f;
    }

    // Get item information
    void getData() {
        cout << "\nEnter Item Name: ";
        getline(cin >> ws, itemName);

        cout << "Enter Item Code: ";
        cin >> itemCode;

        cout << "Enter Item Price (RM): ";
        cin >> itemPrice;

        cout << "Enter Quantity in Stock: ";
        cin >> qtyInStock;

        if (itemPrice < 0 || qtyInStock < 0) {
            cout << "Invalid price or quantity. Please enter the data again.\n";
            itemPrice = 0.0f;
            qtyInStock = 0;
        }
    }

    // Buy items from inventory
    void buy() {
        int quantity;

        cout << "\nEnter quantity to buy: ";
        cin >> quantity;

        if (quantity <= 0) {
            cout << "Invalid quantity.\n";
        }
        else if (quantity > qtyInStock) {
            cout << "Not enough stock available.\n";
        }
        else {
            float amount = itemPrice * quantity;

            qtyInStock -= quantity;
            totalEarned += amount;

            cout << fixed << setprecision(2);
            cout << "Purchase successful!\n";
            cout << "Total payment: RM " << amount << endl;
        }
    }

    // Add stock
    void addStock() {
        int quantity;

        cout << "\nEnter quantity to add: ";
        cin >> quantity;

        if (quantity <= 0) {
            cout << "Invalid quantity.\n";
        }
        else {
            qtyInStock += quantity;
            cout << "Stock added successfully.\n";
            cout << "Current stock: " << qtyInStock << endl;
        }
    }

    // Apply discount to item price
    void discountPrice() {
        float discount;

        cout << "\nEnter discount percentage (0-100): ";
        cin >> discount;

        if (discount < 0 || discount > 100) {
            cout << "Invalid discount percentage.\n";
        }
        else {
            itemPrice = itemPrice * (1 - discount / 100);

            cout << fixed << setprecision(2);
            cout << "Discount applied successfully.\n";
            cout << "New item price: RM " << itemPrice << endl;
        }
    }

    // Display item information
    void printDetail() {
        cout << "\n========== INVENTORY DETAILS ==========\n";
        cout << "Item Name       : " << itemName << endl;
        cout << "Item Code       : " << itemCode << endl;
        cout << fixed << setprecision(2);
        cout << "Item Price      : RM " << itemPrice << endl;
        cout << "Quantity in Stock: " << qtyInStock << endl;
        cout << "Total Earned    : RM " << totalEarned << endl;
        cout << "=======================================\n";
    }
};

int main() {
    Inventory item;
    int choice;

    cout << "===== INVENTORY MANAGEMENT SYSTEM =====\n";
    cout << "Enter inventory item details first.\n";

    item.getData();

    do {
        cout << "\n============== MENU ==============\n";
        cout << "1. Buy Item\n";
        cout << "2. Add Stock\n";
        cout << "3. Apply Discount\n";
        cout << "4. Display Item Details\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            item.buy();
            break;

        case 2:
            item.addStock();
            break;

        case 3:
            item.discountPrice();
            break;

        case 4:
            item.printDetail();
            break;

        case 5:
            cout << "Exiting program. Goodbye!\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 5);

    return 0;
}
