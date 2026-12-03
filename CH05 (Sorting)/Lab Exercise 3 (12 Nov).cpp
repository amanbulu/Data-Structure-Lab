/*
    LAB (SIMPLE SORT)
    Bubble sort (improved), selection sort and insertion sort in ONE program.
    All three sort the data in DESCENDING order (largest to smallest).

    Group members:
        1. Mohamad Syahmi Haikal bin Mohd Fauzi (A25CS0092)
        2. Adib Ashman bin Hamidi (A25CS0172)
*/

#include <iostream>
#include <iomanip>
using namespace std;

const int SIZE = 6;

// ---------------------------------------------------------------
// Helper functions
// ---------------------------------------------------------------
void printArray(const int a[], int n)
{
    for (int i = 0; i < n; i++)
        cout << setw(3) << a[i];
}

void copyArray(const int source[], int target[], int n)
{
    for (int i = 0; i < n; i++)
        target[i] = source[i];
}

void printPass(int pass, const int a[], int n, int comp, int swp,
               int totalComp, int totalSwap)
{
    cout << "After pass " << pass << " :";
    printArray(a, n);
    cout << "   | this pass: comp = " << comp << ", swap = " << swp
         << " | total: comp = " << setw(2) << totalComp
         << ", swap = " << setw(2) << totalSwap << endl;
}

// ---------------------------------------------------------------
// 1. IMPROVED BUBBLE SORT (descending)
//    - the smaller value bubbles to the end of the array
//    - the flag "swapped" stops the sort when a pass makes no swap
// ---------------------------------------------------------------
void bubbleSort(int a[], int n, int &totalComp, int &totalSwap)
{
    bool swapped = true;
    totalComp = 0;
    totalSwap = 0;

    cout << "BUBBLE SORT (improved, descending)" << endl;
    cout << "Initial     :";
    printArray(a, n);
    cout << endl;

    for (int pass = 1; pass < n && swapped; pass++)
    {
        int comp = 0, swp = 0;
        swapped = false;

        for (int i = 0; i < n - pass; i++)
        {
            comp++;
            if (a[i] < a[i + 1])            // ascending used ">", descending uses "<"
            {
                int temp = a[i];
                a[i] = a[i + 1];
                a[i + 1] = temp;
                swp++;
                swapped = true;
            }
        }

        totalComp += comp;
        totalSwap += swp;
        printPass(pass, a, n, comp, swp, totalComp, totalSwap);
    }
    cout << "Total comparison = " << totalComp
         << ", total swap/exchange = " << totalSwap << endl << endl;
}

// ---------------------------------------------------------------
// 2. SELECTION SORT (descending)
//    - find the LARGEST value in the unsorted part and place it at the front
//    - swap only when the largest value is not already in its place
// ---------------------------------------------------------------
void selectionSort(int a[], int n, int &totalComp, int &totalSwap)
{
    totalComp = 0;
    totalSwap = 0;

    cout << "SELECTION SORT (descending)" << endl;
    cout << "Initial     :";
    printArray(a, n);
    cout << endl;

    for (int pass = 1; pass < n; pass++)
    {
        int first = pass - 1;               // position to be filled in this pass
        int largest = first;
        int comp = 0, swp = 0;

        for (int i = first + 1; i < n; i++)
        {
            comp++;
            if (a[i] > a[largest])          // ascending used "<" to find the smallest
                largest = i;
        }

        if (largest != first)
        {
            int temp = a[first];
            a[first] = a[largest];
            a[largest] = temp;
            swp++;
        }

        totalComp += comp;
        totalSwap += swp;
        printPass(pass, a, n, comp, swp, totalComp, totalSwap);
    }
    cout << "Total comparison = " << totalComp
         << ", total swap/exchange = " << totalSwap << endl << endl;
}

// ---------------------------------------------------------------
// 3. INSERTION SORT (descending)
//    - take the next value (key) and shift the smaller values to the right
//    - every shift of a value is counted as one exchange
// ---------------------------------------------------------------
void insertionSort(int a[], int n, int &totalComp, int &totalSwap)
{
    totalComp = 0;
    totalSwap = 0;

    cout << "INSERTION SORT (descending)" << endl;
    cout << "Initial     :";
    printArray(a, n);
    cout << endl;

    for (int pass = 1; pass < n; pass++)
    {
        int key = a[pass];
        int j = pass - 1;
        int comp = 0, swp = 0;

        while (j >= 0)
        {
            comp++;
            if (a[j] < key)                 // ascending used ">", descending uses "<"
            {
                a[j + 1] = a[j];            // shift the smaller value to the right
                swp++;
                j--;
            }
            else
                break;
        }
        a[j + 1] = key;                     // insert the key at its correct place

        totalComp += comp;
        totalSwap += swp;
        printPass(pass, a, n, comp, swp, totalComp, totalSwap);
    }
    cout << "Total comparison = " << totalComp
         << ", total swap/exchange = " << totalSwap << endl << endl;
}

// ---------------------------------------------------------------
// Main program
// ---------------------------------------------------------------
int main()
{
    const int X[SIZE] = {3, 6, 7, 8, 9, 10};
    int data[SIZE];
    int bComp, bSwap, sComp, sSwap, iComp, iSwap;

    cout << "Array X before sorting :";
    printArray(X, SIZE);
    cout << endl << endl;

    copyArray(X, data, SIZE);
    bubbleSort(data, SIZE, bComp, bSwap);

    copyArray(X, data, SIZE);
    selectionSort(data, SIZE, sComp, sSwap);

    copyArray(X, data, SIZE);
    insertionSort(data, SIZE, iComp, iSwap);

    cout << "Array X after sorting (descending) :";
    printArray(data, SIZE);
    cout << endl << endl;

    cout << "COMPARISON OF EFFICIENCY" << endl;
    cout << left << setw(16) << "Algorithm"
         << setw(18) << "Total comparison"
         << "Total swap/exchange" << endl;
    cout << left << setw(16) << "Bubble sort"    << setw(18) << bComp << bSwap << endl;
    cout << left << setw(16) << "Selection sort" << setw(18) << sComp << sSwap << endl;
    cout << left << setw(16) << "Insertion sort" << setw(18) << iComp << iSwap << endl;

    return 0;
}
