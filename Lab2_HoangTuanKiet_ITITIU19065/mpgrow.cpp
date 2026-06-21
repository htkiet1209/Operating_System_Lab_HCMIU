#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <vector>
#include <string>

using namespace std;

// check growing number function
bool isGrowingNumber(int n) {
    string numStr = to_string(n);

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

// Execute each process 
void checkGrowingNumberProcess(int number, pid_t pid) {
    if (isGrowingNumber(number)) {
        cout << number << " is a growing number on process " << pid << "," << endl;
    } else {
        cout << number << " is not a growing number on process " << pid << "," << endl;
    }
    exit(0); // end process
}

int main() {
    vector<int> numbers;
    int num;
    cout << "mpgrow ";
    // Enter numbers
    for (int i = 0; i < 4; i++) {
        cin >> num;
        numbers.push_back(num);
    }
        
    vector<pid_t> childPids;
    
    // Create 4 process
    for (int i = 0; i < 4; i++) {
        pid_t pid = fork(); // Create child process
        
        if (pid == 0) {
            // take process ID of child process
            pid_t currentPid = getpid();
            checkGrowingNumberProcess(numbers[i], currentPid);
        } else if (pid > 0) {
            // Parrent process
            childPids.push_back(pid);
        } else {
            // processs error
            cerr << "cannot create new process " << endl;
            return 1;
        }
    }
    
    // wait for end child process
    for (int i = 0; i < 4; i++) {
        wait(NULL);
    }
        
    return 0;
}