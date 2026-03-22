# include <iostream>
# include <cmath>
using namespace std;

class BitBooleanArray {
    int bitBooleanArray = 0;
    int size = 0;

    public:
    BitBooleanArray() {};
    BitBooleanArray(int initialState) {
        this->bitBooleanArray = initialState;
    }

    void append(bool state) {
        int mask = (int)pow(2, this->size);
        this->bitBooleanArray = (state ? this->bitBooleanArray | mask : this->bitBooleanArray & ~mask);
        size++;
    }

    void set(int index, bool state) {
        if (index >= size || index < 0) {
            throw new exception;
        }
        int mask = (int)pow(2, index);
        this->bitBooleanArray = (state ? this->bitBooleanArray | mask : this->bitBooleanArray & ~mask);
        size++;
    }

    bool get(int index) {
        if (index >= size || index < 0) {
            throw new exception;
        }
        return (this->bitBooleanArray >> index) % 2;
    }

    void remove(int index) {
        // TODO remove() does not shift array after removal as it's supposed to.
        if (index >= size || index < 0) {
            throw new exception;
        }
        int mask = (int)pow(2, index);
        this->bitBooleanArray = this->bitBooleanArray & ~mask;
        size--;
    }
    
    bool pop(int index) {
        // TODO pop() does not shift array after removal as it's supposed to.
        if (index >= size || index < 0) {
            throw new exception;
        }
        bool poppedBit = (this->bitBooleanArray >> index) % 2;
        int mask = (int)pow(2, index);
        this->bitBooleanArray = this->bitBooleanArray & ~mask;
        size--;
        return poppedBit;
    }
    
    int getSize() {
        return this->size;
    }

    void print() {
        int bitBooleanArrayCopy = this->bitBooleanArray;
        while (bitBooleanArrayCopy > 0) {
            cout << bitBooleanArrayCopy % 2 << " ";
            bitBooleanArrayCopy = (int)(bitBooleanArrayCopy / 2.0); 
        }
    }
};

int main() {
    BitBooleanArray bitBooleanArray = BitBooleanArray(0);

    bitBooleanArray.append(1);
    bitBooleanArray.append(0);
    bitBooleanArray.append(1);
    bitBooleanArray.append(1);

    cout << "bitBooleanArray: ";
    bitBooleanArray.print();

    cout << endl;
    return 0;
}