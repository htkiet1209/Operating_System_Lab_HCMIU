#include <iostream>
#include <cmath>   
using namespace std;

// Check prime number
bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    int numbers[4];

    cout << "prime: ";
    for (int i = 0; i < 4; i++) {
        cin >> numbers[i];
    }

    for (int i = 0; i < 4; i++) {
        if (isPrime(numbers[i]))
            cout << numbers[i] << " is a prime.\n";
        else
            cout << numbers[i] << " is not a prime.\n";
    }

    return 0;
}
