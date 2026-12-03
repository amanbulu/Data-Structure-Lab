//LAB 6

//ADIB ASHMAN BIN HAMIDI A25CS0172
//MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092

// program 2.31
// medicalInfo.cpp - array of class


#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class medicalInfo {
private:
    string medicine;
    string disease;

public:
    void setMedicine(string m) {
        medicine = m;
    }

    void setDisease(string d) {
        disease = d;
    }

    string getMed() {
        return medicine;
    }

    string getDisease() {
        return disease;
    }
};

void checkMedicine(medicalInfo x[], int size) {
    string sickness;
    bool found = false;

    cout << "\nEnter the disease: ";
    getline(cin, sickness);

    for (int n = 0; n < size; n++) {
        if (sickness == x[n].getDisease()) {
            cout << "\nThe medicine for " << sickness
                 << " is " << x[n].getMed() << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nSorry, we haven't found any medicine for your disease yet.";
        cout << "\nPlease refer to other physician." << endl;
    }
}

int main() {
    medicalInfo data[5];
    ifstream inputFile("Lab6Data.txt");

    if (!inputFile.is_open()) {
        cout << "Error: Cannot open Lab6Data.txt" << endl;
        return 1;
    }

    string medicine, disease;
    int n = 0;

    while (n < 5 && inputFile >> medicine >> disease) {
        data[n].setMedicine(medicine);
        data[n].setDisease(disease);
        n++;
    }

    inputFile.close();

    if (n == 0) {
        cout << "Error: No data found in file." << endl;
        return 1;
    }

    cout << "\nList of disease and the medicine:";

    for (int i = 0; i < n; i++) {
        cout << "\n" << data[i].getMed()
             << " " << data[i].getDisease();
    }

    checkMedicine(data, n);

    return 0;
}