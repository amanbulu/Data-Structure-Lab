// MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092
// ADIB ASHMAN BIN HAMIDI A25CS0173

// Question 1 : Program 3.7

#include <iostream>
#include <cstdlib>
using namespace std;

int fun1(int n)
{
    if (n <= 0)                 // base case (terminal case)
        return 0;
    else if (n <= 1)            // base case (terminal case)
        return 1;
    else                        // recursive case
        return fun1(n - 1) + fun1(n - 2);
}

int main()
{
    cout << fun1(5) << endl;
    system("pause");
    return 0;
}
