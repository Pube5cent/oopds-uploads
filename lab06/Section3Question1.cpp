#include <iostream>
using namespace std;
 
// Abstract class
class AbstractSeq {
public:
   virtual int fun(int k) = 0;
 
   void printSeq(int k, int m) {
       for (int i = k; i <= m; i++) {
           cout << fun(i) << " ";
       }
       cout << endl;
   }
 
   int sumSeq(int k, int m) {
       int sum = 0;
       for (int i = k; i <= m; i++) {
           sum += fun(i);
       }
       return sum;
   }
};
 
// Odd sequence class
class OddSeq : public AbstractSeq {
public:
   int fun(int k) {
       return 2 * k - 1;
   }
};
 
// Square sequence class
class SquareSeq : public AbstractSeq {
public:
   int fun(int k) {
       return k * k;
   }
};
 
int main() {
   OddSeq odd;
   SquareSeq square;
 
   cout << "Odd Sequence (k=1 to 5): ";
   odd.printSeq(1, 5);
   cout << "Sum = " << odd.sumSeq(1, 5) << endl;
 
   cout << "\nSquare Sequence (k=1 to 5): ";
   square.printSeq(1, 5);
   cout << "Sum = " << square.sumSeq(1, 5) << endl;
 
   return 0;
}