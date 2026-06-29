#include <iostream>
using namespace std;

// Loop version
unsigned long long factorialIterative(int n) {
    unsigned long long result = 1;
    for (int i = 1; i <= n; ++i) result *= i;
    return result;
}

// Recursion version
unsigned long long factorialRecursive(int n) {
    if (n <= 1) return 1;
    return n * factorialRecursive(n - 1);
}

int main() {
    int num = 5;
    cout << "Iterative: " << factorialIterative(num) << endl;
    cout << "Recursive: " << factorialRecursive(num) << endl;
    return 0;
}