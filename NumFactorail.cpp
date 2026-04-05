#include <iostream>
using namespace std;
unsigned long long recursiveFactorial(int n) {
    if (n < 0) {
        return 0; 
    }   if (n == 0) {
        return 1;
    }
    return (unsigned long long)n * recursiveFactorial(n - 1);
}
int main() {
    int num;
    cout << "Enter a non-negative integer: ";
    cin >> num;
    unsigned long long result = recursiveFactorial(num);
    if (num < 0) {
        cout << "Error: Factorial is not defined for negative numbers." << endl;
    } else {
        cout << "Factorial of " << num << " is " << result << endl;
    }
    return 0;
}