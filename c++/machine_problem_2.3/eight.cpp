# include <iostream>
using namespace std;

int main() {
    char classId;
    string shipClass;

    cout << "Class ID: ";
    cin >> classId;

    switch (classId) {
        case 'B': shipClass = "Battleship"; break;
        case 'b': shipClass = "Battleship"; break;
        case 'C': shipClass = "Cruiser"; break;
        case 'c': shipClass = "Cruiser"; break;
        case 'D': shipClass = "Destroyer"; break;
        case 'd': shipClass = "Destroyer"; break;
        case 'F': shipClass = "Frigate"; break;
        case 'f': shipClass = "Frigate"; break;
    }

    cout << "Ship Class: " << shipClass << endl;
    return 0;
}