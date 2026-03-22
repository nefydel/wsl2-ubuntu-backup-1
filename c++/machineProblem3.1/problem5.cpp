# include <iostream>
using namespace std;

int main() {
    int number;
    int previous = 0;
    int current = 1;

    cout << "Number: ";
    cin >> number;

    cout << "Fibbonacci: ";
    cout << current << " ";
    for (int i=1; i < number; i++) {
        current += previous;
        cout << current << " ";
        previous = current - previous;
    }

    cout << endl;
    return 0;
}