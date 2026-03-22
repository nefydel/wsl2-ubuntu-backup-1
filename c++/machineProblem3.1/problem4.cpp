# include <iostream>
using namespace std;

int main() {
    int number;
    int reversedNumber = 0;

    cout << "Number: ";
    cin >> number;

    while (number > 0) {
        // r = r * 10 + n mod 10
        reversedNumber = reversedNumber * 10 + number % 10;
        number /= 10;
    }

    cout << "Reversed: " << reversedNumber << endl;
    return 0;
}