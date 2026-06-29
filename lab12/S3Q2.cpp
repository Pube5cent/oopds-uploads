#include <iostream>
using namespace std;

// Converted to recursion
void sign(int n) {
    if (n <= 0) return; // Base case: stop when n is 0 or less
    cout << n << " ";   // Print current number
    sign(n - 1);        // Recursive call replaces the loop decrement
}

int main() {
    sign(5); // Driver test
    return 0;
}