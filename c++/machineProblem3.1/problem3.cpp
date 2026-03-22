# include <iostream>
using namespace std;

int main() {
    int number;
    int factorial;

    cout << "Number: ";
    cin >> number;

    factorial = number;
    for (int i=1; i < number; i++) {
        factorial *= i;
    }

    cout << "Factorial: " << factorial << endl;
    return 0;
}