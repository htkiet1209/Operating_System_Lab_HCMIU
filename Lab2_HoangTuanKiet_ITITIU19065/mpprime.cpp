#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <vector>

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

// Check Prime process
void checkPrimeProcess(int number) {
    if (isPrime(number)) {
        cout << number << " is a prime" << endl;
    } else {
        cout << number << " is not a prime" << endl;
    }
    exit(0); // end processes
}

int main() {
    vector<int> numbers;
    int num;
    cout << "mpprime ";
    // Enter 4 number to check
    for (int i = 0; i < 4; i++) {
        cin >> num;
        numbers.push_back(num);
    }
    
    // Tạo 4 process
    for (int i = 0; i < 4; i++) {
        pid_t pid = fork(); // Tạo process con
        
        if (pid == 0) {
            // Process con
            checkPrimeProcess(numbers[i]);
        } else if (pid < 0) {
            // Lỗi khi tạo process
            cerr << "cannot create new process!" << endl;
            return 1;
        }
    }
    
    // Process cha đợi tất cả process con kết thúc
    for (int i = 0; i < 4; i++) {
        wait(NULL);
    }
        
    return 0;
}