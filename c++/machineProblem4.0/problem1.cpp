# include <iostream>
using namespace std;

int main() {
    int upperRange;
    
    cout << "Upper range: ";
    cin >> upperRange;

    cout << "Even numbers between 1 to " << upperRange << ":";
    for (int i = 2; i <= upperRange; i += 2) {
        cout << " " << i;
    }

    cout << endl;
    return 0;
}