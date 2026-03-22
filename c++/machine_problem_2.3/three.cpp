#include <iostream>
using namespace std;

int main()
{
    char character;

    cout << "Input character: ";
    cin >> character;

    if ((character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z'))
        cout << "'" << character << "' is in the alphabet" << endl;
    else
        cout << "'" << character << "' is not in the alphabet" << endl;

    return 0;
}
