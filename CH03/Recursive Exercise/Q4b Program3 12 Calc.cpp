// MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092
// ADIB ASHMAN BIN HAMIDI A25CS0173

// Data Structures and Algorithms, Lab 1: Output and Errors Tracing
// Question 4(b) : Program 3.12 Product function

#include <iostream>
#include <cstdlib>
using namespace std;

int Calc(int n)
{
    if (n < 0)
        return n;                           // base case
    else
        return Calc(n - 1) * Calc(n - 2);   // recursive case
}

int main()
{
    cout << Calc(5) << endl;
    system("pause");
    return 0;
}
