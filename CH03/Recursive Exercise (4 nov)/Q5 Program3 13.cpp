// MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092
// ADIB ASHMAN BIN HAMIDI A25CS0173

// Question 5 : Program 3.13 function_1()

#include <iostream>
#include <cstdlib>
using namespace std;

int function_1(int m, int n)
{
    if (n == 0)
        return 1;
    else
        return (m * function_1(m, n - 5) + 3);
}   // end fun1

int main()
{
    cout << function_1(5, 15) << endl;      // part (a) and (b)

    // Part (c): function_1(5, 12) never reaches n == 0 (12, 7, 2, -3, -8, ...),
    // so it recurses forever and crashes with a stack overflow. Do not run it.
    // cout << function_1(5, 12) << endl;

    system("pause");
    return 0;
}
