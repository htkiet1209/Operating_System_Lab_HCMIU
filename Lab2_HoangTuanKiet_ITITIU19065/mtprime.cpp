#include <iostream>
#include <thread>
#include <vector>
#include <cmath>

using namespace std;

// check prime function
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

// thread execute each function
void checkPrime(int number, vector<string>& results, int index) {
    if (isPrime(number)) {
        results[index] = to_string(number) + " is a prime";
    } else {
        results[index] = to_string(number) + " is not a prime";
    }
}

int main() {
    vector<int> numbers(4);
    vector<string> results(4);
    vector<thread> threads;
    
    cout << "mtprime ";
    for (int i = 0; i < 4; i++) {
        cin >> numbers[i];
    }
    
    // create threads
    for (int i = 0; i < 4; i++) {
        threads.push_back(thread(checkPrime, numbers[i], ref(results), i));
    }
    
    // wait all thread to finish
    for (auto& th : threads) {
        th.join();
    }
    
    // print output
    for (const auto& result : results) {
        cout << result << endl;
    }
    
    return 0;
}