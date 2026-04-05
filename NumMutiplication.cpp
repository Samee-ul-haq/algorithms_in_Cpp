#include <iostream>
using namespace std;
long long recursiveMultiply(int a, int b) {
    if (b == 0) {
        return 0;
    }    
    return (long long)a + recursiveMultiply(a, b - 1);
}
int main() {
    int num1, num2;
    cout << "Enter first positive number: ";
    cin >> num1;
    cout << "Enter second positive number: ";
    cin >> num2;
    long long result = recursiveMultiply(num1, num2);
    cout << "Result: " << result << endl;
    return 0;
}
