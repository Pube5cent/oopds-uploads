#include <iostream>
#include <iomanip>

using namespace std;

class NumberArray {
private:
    double *aPtr;
    int arraySize;

public:
    // Constructor and Destructor
    NumberArray(const NumberArray &);
    NumberArray(int size, double value);
    ~NumberArray() { 
        if (arraySize > 0) delete [] aPtr; 
    }

    // Member functions
    void print() const;
    void setValue(double value);
};

// Copy Constructor (Deep Copy)
NumberArray::NumberArray(const NumberArray &obj) {
    arraySize = obj.arraySize;
    aPtr = new double[arraySize];
    for (int index = 0; index < arraySize; index++)
        aPtr[index] = obj.aPtr[index];
}

// Parameterized Constructor
NumberArray::NumberArray(int size, double value) {
    arraySize = size;
    aPtr = new double[arraySize];
    setValue(value);
}

void NumberArray::setValue(double value) {
    for (int index = 0; index < arraySize; index++)
        aPtr[index] = value;
}

void NumberArray::print() const {
    for (int index = 0; index < arraySize; index++)
        cout << aPtr[index] << " ";
}

int main() {
    // Create first object
    NumberArray first(3, 10.5);
    
    // Create second object using the copy constructor
    NumberArray second = first;

    cout << setprecision(2) << fixed << showpoint;

    cout << "Value stored in first object is ";
    first.print();

    cout << "\nValue stored in second object is ";
    second.print();

    cout << "\nOnly the value in second object will be changed.\n";
    
    // Change value in the second object only
    second.setValue(20.5);

    cout << "Value stored in first object is ";
    first.print();

    cout << endl << "Value stored in second object is ";
    second.print();

    return 0;
}