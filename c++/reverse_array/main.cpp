# include <iostream>
using namespace std;

int* returnReversedArray(const int* array, const int SIZE);
void reverseArray(int* array, const int SIZE);

int main() {
    constexpr int SIZE = 5;
    int numbers[SIZE] = {5, 10, 15, 20, 25};

    reverseArray(numbers, SIZE);
    for (int i=0; i<SIZE; i++) {
        cout << numbers[i] << " ";
    }

    cout << endl;
    return 0;
}

int* returnReversedArray(const int* array, const int SIZE) {
    int* reversedArray = new int[SIZE];
    for (int i=0; i<SIZE; i++) {
        reversedArray[i] = array[SIZE-i-1];
    }
    return reversedArray;
}

void reverseArray(int* array, const int SIZE) {
    for (int i=0; i<SIZE/2; i++) {
        int otherValue = array[SIZE-i-1];
        array[SIZE-i-1] = array[i];
        array[i] = otherValue;
    }
}
