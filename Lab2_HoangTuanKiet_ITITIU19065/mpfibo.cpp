#include <iostream>
#include <unistd.h>   
#include <sys/wait.h> 
using namespace std;

// Check fibo function
bool isFibonacci(int n) {
    if (n < 0) return false;
    if (n == 0 || n == 1) return true;

    int a = 0, b = 1, c = a + b;
    while (c <= n) {
        if (c == n)
            return true;
        a = b;
        b = c;
        c = a + b;
    }
    return false;
}

int main() {
    int numbers[4];

    cout << "mpfibo: ";
    for (int i = 0; i < 4; ++i)
        cin >> numbers[i];

    for (int i = 0; i < 4; ++i) {
        pid_t pid = fork();

        if (pid < 0) {
            cerr << "cannot create new process" << endl;
            return 1;
        } 
        else if (pid == 0) {
            // Create process
            int num = numbers[i];
            if (isFibonacci(num))
                cout << num << " is a Fibonacci member" << endl;
            else
                cout << num << " is not a Fibonacci member" << endl;
            _exit(0); // End child process
        }
    }

    // Wait child processes finished
    for (int i = 0; i < 4; ++i)
        wait(NULL);

    return 0;
}
