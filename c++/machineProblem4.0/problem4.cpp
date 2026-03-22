# include <iostream>
using namespace std;

int main() {
    int upperLimit;
    int sum = 0;

    cout << "Upper limit of even number: ";
    cin >> upperLimit;

    for (int i = 2; i <= upperLimit; i += 2) {
        sum += i;
    }

    cout << "Sum of even numbers 1-" << upperLimit << ": " << sum << endl; 
    return 0;
}