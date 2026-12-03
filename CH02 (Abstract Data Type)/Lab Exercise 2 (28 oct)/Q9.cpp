// Question 9

#include <iostream>
#include <iomanip>
#include <cstring>
#include <fstream>
#include <cctype>
using namespace std;

struct FoodMenu
{
    char description[25];
    char foodType;
    double price;
};

void ReadData(FoodMenu &);
void DisplayData(FoodMenu);

int main()
{
    FoodMenu menu1;
    int option;

    do
    {
        cout << “1. Read food item from keyboard and write to binary file\n”;
        cout << “2. Read food menu from binary file and display to the screen\n”;
        cout << “3. Exit\n”;
        cout << “Enter option: “;
        cin >> option;
        cin.ignore();

        switch (option)
        {
            case 1:
                cout << “Write into file\n”;
                ReadData(menu1);
                break;

            case 2:
                cout << “Read from file\n”;
                DisplayData(menu1);
                break;

            case 3:
                cout << “Exit from program. Thank you\n”;
                break;

            default:
                cout << “Invalid data. Try again!\n\n”;
        }

    } while (option != 3);

    return 0;
}

void ReadData(FoodMenu &ml)
{
    char repeat;
    fstream fFood;

    fFood.open(“menu.dat”, ios::out | ios::binary | ios::app);

    if (!fFood)
    {
        cout << “Error opening file!\n”;
        return;
    }

    do
    {
        cout << “Enter the following data about a food menu:\n”;

        cout << “Description: “;
        cin.getline(ml.description, 25);

        cout << “Food Type:\n”;
        cout << “1. Malay food\n”;
        cout << “2. Chinese food\n”;
        cout << “3. Indian food\n”;
        cout << “4. Western food\n”;
        cout << “Enter the food type: “;
        cin >> ml.foodType;

        cout << “Price: RM”;
        cin >> ml.price;

        fFood.write(reinterpret_cast<char*>(&ml), sizeof(ml));

        cout << “Do you want to enter another record? (Y/N): “;
        cin >> repeat;
        cin.ignore();

    } while (toupper(repeat) == ‘Y’);

    fFood.close();
}

void DisplayData(FoodMenu ml)
{
    fstream fFood;

    fFood.open(“menu.dat”, ios::in | ios::binary);

    if (!fFood)
    {
        cout << “Error opening file or no menu file exists!\n”;
        return;
    }

    while (fFood.read(reinterpret_cast<char*>(&ml), sizeof(ml)))
    {
        cout << “\nFood Description: “ << ml.description << endl;

        cout << “Food Type: “;

        if (ml.foodType == ‘1’)
            cout << “Malay food style.\n”;
        else if (ml.foodType == ‘2’)
            cout << “Chinese food style.\n”;
        else if (ml.foodType == ‘3’)
            cout << “Indian food style.\n”;
        else if (ml.foodType == ‘4’)
            cout << “Western food style.\n”;
        else
            cout << “Unknown food type.\n”;

        cout << “Price: RM” << fixed << setprecision(2)
             << ml.price << “\n”;
    }

    fFood.close();
}