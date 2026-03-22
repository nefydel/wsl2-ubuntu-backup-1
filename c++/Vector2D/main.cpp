# include <iostream>
# include "Vector2D.hpp"
using namespace std;

int main() {
    Vector2D vOne = Vector2D(1, 1);
    Vector2D vTwo = Vector2D(2, 2);
    Vector2D vThree = vOne.plus(vTwo);
    Vector2D unitVThree = vOne.plus(vTwo).normalize();

    cout << "vOne: " << vOne.x << ", " << vOne.y << endl;
    cout << "vTwo: " << vTwo.x << ", " << vTwo.y << endl;
    cout << "vThree: " << vThree.x << ", " << vThree.y << endl;
    cout << "unitVThree: " << unitVThree.x << ", " << unitVThree.y << endl;
    return 0;
}