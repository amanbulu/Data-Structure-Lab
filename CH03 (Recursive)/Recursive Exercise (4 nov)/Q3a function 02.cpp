// MOHAMAD SYAHMI HAIKAL BIN MOHD FAUZI A25CS0092
// ADIB ASHMAN BIN HAMIDI A25CS0173

// Question 3(a) : Program 3.10 called with the value 3 (takdak error)

#include <iostream>
using namespace std;

void function_02(int n)
{
    if (n > 1)
        function_02(n - 2);
    cout << n << " ";
}

int main()
{
    function_02(3);
    cout << endl;
    return 0;
}
