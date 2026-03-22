# include <iostream>
# include "LinkedList.hpp"
using namespace std;

int main() {
    LinkedList<string> animals;
    animals.append("Alligator");
    animals.append("Giraffe");
    animals.append("Orangutan");
    animals.append("Python");
    animals.append("Zebra");

    LinkedList<int> hundreds;
    hundreds.append(100);
    hundreds.append(200);
    hundreds.append(300);
    hundreds.append(400);
    hundreds.append(500);

    LinkedList<bool> states;
    states.append(true);
    states.append(1);
    states.append(0);
    states.append(false);

    cout << "Animals: " << animals.toString() << endl;
    cout << "hundreds: " << hundreds.toString() << endl;
    cout << "States: " << states.toString() << endl;
    return 0;
}