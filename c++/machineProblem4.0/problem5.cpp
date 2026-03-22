# include <iostream>
using namespace std;

int main() {
    int operandOne;

    cout << "Number: ";
    cin >> operandOne;

    for (int i = 1; i <= 10; i++) {
        cout << operandOne << " * " << i << " = " << operandOne * i << endl;
    }

    return 0;
}