// MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092
// ADIB ASHMAN BIN HAMIDI A25CS0173

// Question 3(a) : Program 3.9 called with the value 3

/* this program has error. n decreases (3, 2, 1, 0, -1, ...) so the
 condition n < 5 is always true. The recursion never stops, so the program keeps
 printing and finally crashes with a stack overflow. */

#include <iostream>
using namespace std;

void function_01(int n)
{
    cout << "Calling function_01\n";
    if (n < 5)
        function_01(n - 1);
}

int main()
{
    function_01(3);
    return 0;
}
