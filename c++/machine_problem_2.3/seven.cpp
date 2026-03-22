#include <iostream>
using namespace std;

int main()
{
    int windSpeed;
    string category;

    cout << "Wind Speed: ";
    cin >> windSpeed;

    if (windSpeed < 25) category = "not a strong wind";
    else if (windSpeed < 55) category = "gale";
    else if (windSpeed < 39) category = "strong wind";
    else if (windSpeed < 73) category = "whole gale";
    else category = "hurricane";

    cout << "Category: " << category << endl;

    return 0;
}
