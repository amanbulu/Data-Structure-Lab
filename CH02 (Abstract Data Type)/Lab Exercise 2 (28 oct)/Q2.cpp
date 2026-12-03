// MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092
// ADIB ASHMAN BIN HAMIDI A25CS0173

// Exercise 3 : Problem Solving, Question 2
// A menu driven program for AiwahShop Enterprise.
//   AddItem     : stores the information of a new item in a binary file (product.dat).
//   DisplayItem : reads the binary file and displays the stock report on the screen
//                 and also writes the same report to a text file (report.txt).

#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <cstring>
#include <limits>
using namespace std;

const char DATA_FILE[]   = "product.dat";
const char REPORT_FILE[] = "report.txt";
const int  LINE_WIDTH    = 72;

// A fixed size char array is used for the name so the whole record can be written to a binary file
struct Item
{
    char   name[50];
    double price;
    int    quantity;
};

void   displayMenu();
void   AddItem();
void   DisplayItem();
void   writeReport(ostream& out, const vector<Item>& items);
void   printCentered(ostream& out, const string& text);
string formatRM(double amount);

int main()
{
    int choice;

    do
    {
        displayMenu();
        cin >> choice;

        if (cin.eof())              // input stream closed, stop the program
            break;
        if (cin.fail())             // user typed something that is not a number
        {
            cin.clear();
            choice = 0;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            case 1:
                AddItem();
                break;
            case 2:
                DisplayItem();
                break;
            case 3:
                cout << "\nProgram ended. Thank you!\n";
                break;
            default:
                cout << "\nInvalid option. Please select 1, 2 or 3.\n";
        }
    } while (choice != 3);

    return 0;
}

void displayMenu()
{
    cout << "\n1. Add new item in the product file\n";
    cout << "2. Display all items\n";
    cout << "3. Exit\n";
    cout << "Select option: ";
}

// Reads the details of a new item and appends it to the binary file
void AddItem()
{
    Item   item = {};
    string name;

    cout << "\nItem name: ";
    getline(cin, name);
    cout << "Price per item: RM";
    cin >> item.price;
    cout << "Quantity: ";
    cin >> item.quantity;

    if (cin.fail() || item.price < 0 || item.quantity < 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid price or quantity. The item was not saved.\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    strncpy(item.name, name.c_str(), sizeof(item.name) - 1);   // last byte stays '\0'

    ofstream file(DATA_FILE, ios::binary | ios::app);
    if (!file)
    {
        cout << "\nError: unable to open " << DATA_FILE << ".\n";
        return;
    }

    file.write(reinterpret_cast<const char*>(&item), sizeof(Item));
    file.close();

    cout << "\nItem saved successfully.\n";
}

// Reads every record from the binary file, then shows the report on the screen and in report.txt
void DisplayItem()
{
    ifstream file(DATA_FILE, ios::binary);
    if (!file)
    {
        cout << "\nNo product file found. Please add an item first.\n";
        return;
    }

    vector<Item> items;
    Item item;

    while (file.read(reinterpret_cast<char*>(&item), sizeof(Item)))
        items.push_back(item);
    file.close();

    if (items.empty())
    {
        cout << "\nThe product file is empty. Please add an item first.\n";
        return;
    }

    cout << endl;
    writeReport(cout, items);                  // to the screen

    ofstream report(REPORT_FILE);
    if (!report)
    {
        cout << "\nError: unable to create " << REPORT_FILE << ".\n";
        return;
    }
    writeReport(report, items);                // to report.txt
    report.close();

    cout << "\nThe report has also been saved to " << REPORT_FILE << ".\n";
}

// The same function is used for the screen (cout) and the text file (ofstream)
void writeReport(ostream& out, const vector<Item>& items)
{
    printCentered(out, "PRODUCT STOCK REPORT");
    printCentered(out, "AiwahShop Enterprise");
    out << endl;

    out << string(LINE_WIDTH, '-') << endl;
    out << left  << setw(5) << "Bil" << setw(30) << "Item Name"
        << right << setw(14) << "Price per Item" << setw(10) << "Quantity"
        << setw(13) << "Total" << endl;
    out << string(LINE_WIDTH, '-') << endl;

    for (size_t i = 0; i < items.size(); i++)
    {
        double total = items[i].price * items[i].quantity;

        out << left  << setw(5) << (to_string(i + 1) + ".") << setw(30) << items[i].name
            << right << setw(14) << fixed << setprecision(2) << items[i].price
            << setw(10) << items[i].quantity
            << setw(13) << formatRM(total) << endl;
    }

    out << string(LINE_WIDTH, '-') << endl;
}

void printCentered(ostream& out, const string& text)
{
    int space = (LINE_WIDTH - static_cast<int>(text.length())) / 2;
    out << string(space, ' ') << text << endl;
}

// converts an amount to text such as RM120.00
string formatRM(double amount)
{
    ostringstream oss;
    oss << "RM" << fixed << setprecision(2) << amount;
    return oss.str();
}
