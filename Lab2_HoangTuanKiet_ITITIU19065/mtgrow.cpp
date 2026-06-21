#include <iostream>
#include <thread>
#include <vector>
#include <string>


using namespace std;
//check growing number function
bool isGrowingNumber(int number) {
    string numStr = to_string(number);
    if (numStr.length() <= 1) {
        return false;
    }
    
    for (size_t i = 0; i < numStr.length() - 1; i++) {
        if (numStr[i] >= numStr[i + 1]) {
            return false;
        }
    }
    
    return true;
}

// thread execute each function
void checkNumber(int number, int index) {
    bool result = isGrowingNumber(number);   
    if (result) {
        cout << number << " is a growing number" << endl;
    } else {
        cout << number << " is not a growing number" << endl;
    }
}

int main() {
    vector<int> numbers;
    vector<thread> threads;
    
    cout << "mtgrow ";
    
    // Enter numeber
    for (int i = 0; i < 4; i++) {
        int num;
        cin >> num;
        numbers.push_back(num);
    }
        
    //Create 4 thread
    for (int i = 0; i < 4; i++) {
        threads.push_back(thread(checkNumber, numbers[i], i));
    }
    
    // Wait all thread to finish
    for (auto &th : threads) {
        th.join();
    }
    
    return 0;
}