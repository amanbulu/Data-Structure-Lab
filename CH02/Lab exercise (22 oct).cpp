#include <iostream>
#include <iomanip>
#include <cstring>
#include <fstream> // (i)[cite: 1]
using namespace std;

struct FoodMenu
{
    char description [25];
    char foodType;
    double price;
};

// function prototype
void ReadData (FoodMenu &);
void DisplayData (FoodMenu);

int main()
{
    FoodMenu menul;
    int option;
    do
    {
        cout<< "1. Read food item from keyboard and write to binary file\n";
        cout<< "2. Read food menu from binary file and display to the screen\n";
        cout<< "3. Exit\n";
        cout<< "Enter option:";
        cin>> option;
        cin.ignore ();
        switch (option)
        {
            case 1 : cout << "write into file\n";
                  ReadData (menul);
                  break;
            case 2 : cout << "read from file\n";
                  DisplayData (menul);
                  break;
            case 3 : cout << "Exit from program. Thank you\n";
                  break;
            default : cout<< "invalid data. ";
                  cout<< "try again!\n\n";
        }
    } while (option != 3);

    getch();
    return 0;
}

// ii. Passing the appropriate parameter to ReadData function
void ReadData (FoodMenu & m1) // (ii)[cite: 2]
{
    char repeat;
    fstream fFood;
    
    // iii. Open the file named menu.dat for output in binary mode and append at the end of file
    fFood.open("menu.dat", ios::out | ios::binary | ios::app); // (iii)[cite: 2]

    do
    {
        //Read data about the menu
        cout<< "Enter the following data about a food menu :\n";
        cout<< "Description :";
        cin.getline (m1.description, 25);
        cout<< "Food Type :\n";
        cout<< "1. Malay food\n";
        cout<< "2. Chinese food\n";
        cout<< "3. Indian food\n";
        cout<< "4. Western food\n";
        cout<< "Enter the food type:";
        cin>> m1.foodType;
        cout<< "Price:";
        cin>> m1.price;

        // iv. Write the contents to the binary file
        fFood.write(reinterpret_cast<char*>(&m1), sizeof(m1)); // (iv)[cite: 2]

        cout << "Do you want to enter another record? (Y/N):";
        cin>> repeat;
        cin.ignore ();
    } while (toupper(repeat) == 'Y');

    fFood.close();
}

// v. passing the appropriate parameter to DisplayData function
void DisplayData (FoodMenu m1) // (v)[cite: 2]
{
    fstream fFood;
    // vi. Open the file named menu.dat for input in binary mode
    fFood.open("menu.dat", ios::in | ios::binary); // (vi)[cite: 2]

    // vii. Read the data from file
    fFood.read(reinterpret_cast<char*>(&m1), sizeof(m1)); // (vii)[cite: 2, 3]

    // viii. While file is not end of file
    while (!fFood.eof()) // (viii)[cite: 2]
    {
        cout<<"\nFood Description:" << m1.description <<endl;
        cout<< "Food Type:";
        if (m1.foodType == '1')
            cout<< "Malay food style. \n";
        else if (m1.foodType == '2')
            cout<< "Chinese food style. \n";
        else if (m1.foodType == '3')
            cout<< "Indian food style. \n";
        else
            cout<< "Western food style. \n";
        cout<< "Food Price : "<<m1.price <<endl;
        cout<< endl;

        // vii. Read the data from file inside the loop
        fFood.read(reinterpret_cast<char*>(&m1), sizeof(m1)); // (vii)[cite: 3]
    }
    fFood.close();
}