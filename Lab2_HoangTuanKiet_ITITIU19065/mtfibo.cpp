#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <cmath>

using namespace std;

// check fibonacci function
bool isFibonacci(int n) {
    if (n < 0) return false;
    
    int test1 = 5 * n * n + 4;
    int test2 = 5 * n * n - 4;
    
    int root1 = sqrt(test1);
    int root2 = sqrt(test2);
    
    return (root1 * root1 == test1) || (root2 * root2 == test2);
}

// thread check each number
void checkFibonacci(int number, int index, vector<string>& results) {
    if (isFibonacci(number)) {
        results[index] = to_string(number) + " is a Fibonacci member";
    } else {
        results[index] = to_string(number) + " is not a Fibonacci member";
    }
}

int main() {
    vector<int> numbers(4);
    vector<string> results(4);
    vector<thread> threads;
    
    cout << "mtfibo ";
    for (int i = 0; i < 4; i++) {
        cin >> numbers[i];
    }
    
    // create 4 thread
    for (int i = 0; i < 4; i++) {
        threads.emplace_back(checkFibonacci, numbers[i], i, ref(results));
    }
    
    // wait thread to finished
    for (auto& t : threads) {
        t.join();
    }
    
    //print result
    for (const auto& result : results) {
        cout << result << endl;
    }
    
    return 0;
}