# include <iostream>
using namespace std;

int main() {
    int watts, lumens;

    cout << "Watts: ";
    cin >> watts;

    switch (watts) {
        case 15: lumens = 125; break;
        case 25: lumens = 215; break;
        case 40: lumens = 500; break;
        case 60: lumens = 880; break;
        case 75: lumens = 1000; break;
        case 100: lumens = 1675; break;
        default: lumens = -1;
    }

    cout << "Brightness: " << lumens << endl;

    return 0;
}