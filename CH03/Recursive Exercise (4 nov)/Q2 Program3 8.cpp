// MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092
// ADIB ASHMAN BIN HAMIDI A25CS0173

// Data Structures and Algorithms, Lab 1: Output and Errors Tracing
// Question 2 : Program 3.8 (calculates x raised to the power n)

#include <iostream>
#include <cstdlib>
using namespace std;

int fun2(int, int);

int main()
{
    cout << fun2(7, 3) << endl;
    system("pause");
    return 0;
}

int fun2(int x, int n)
{
    if (n == 0)
        return 1;                       // terminal case: x^0 = 1
    else
        return x * fun2(x, n - 1);      // recursive case: x^n = x * x^(n-1)
}
