#include <iostream>
using namespace std;

int main()
{
    int number;

    cout << "Input number: ";
    cin >> number;

    if (number % 5 == 0 && number % 11 == 0)
    {
        cout << "Number is divisible by 5 and 11" << endl;
    }
    else
    {
        cout << "Number is not divisible by 5 and 11" << endl;
    }

    return 0;
}