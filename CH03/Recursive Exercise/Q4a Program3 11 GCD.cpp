// MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092
// ADIB ASHMAN BIN HAMIDI A25CS0173

// Question 4(a) : Program 3.11 Greatest Common Divisor (GCD) function

#include <iostream>
#include <cstdlib>
using namespace std;

int GCD(int a, int b);

int main()
{
    int first = 3, second = 8;
    cout << GCD(first, second) << endl;
    system("pause");
    return 0;
}

int GCD(int a, int b)
{
    if (a % b == 0)             // base case
        return b;
    else                        // recursive  case
        return GCD(b, a % b);
}
