#include <iostream>
using namespace std;

long long power(int base, int exp) {
    if (exp == 0) {
        return 1;
    }
    return (long long)base * power(base, exp - 1);
}
int main() {
    int base, exp;
    cout << "Enter the base: ";
    cin >> base;
    cout << "Enter the exponent: ";
    cin >> exp;
    long long result = power(base, exp);
    cout << base << " raised to the power " << exp << " is: " << result << endl;
    return 0;
}