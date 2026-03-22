# include <iostream>
using namespace std;

int main() {
    int upperRange;
    
    cout << "Upper range: ";
    cin >> upperRange;

    cout << "Odd numbers between 1 to " << upperRange << ":";
    for (int i = 1; i <= upperRange; i += 2) {
        cout << " " << i;
    }

    cout << endl;
    return 0;
}