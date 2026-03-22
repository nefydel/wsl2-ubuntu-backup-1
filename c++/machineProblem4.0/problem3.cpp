# include <iostream>
using namespace std;

int main() {
    int upperLimit;
    int sum = 0;

    cout << "Upper limit: ";
    cin >> upperLimit;

    for (int i = 1; i <= upperLimit; i++) {
        sum += i;
    }

    cout << "Sum of natural numbers 1-" << upperLimit << ": " << sum << endl; 
    return 0;
}