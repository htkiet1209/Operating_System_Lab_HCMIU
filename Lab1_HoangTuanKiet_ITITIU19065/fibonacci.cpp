#include <iostream>
using namespace std;

//check fibo 
bool isFibonacci(int n){
    if(n==0||n==1) return true;
    int a=0 , b=1;
    while(b<n){
        int temp = a+b;
        a=b;
        b=temp;
    }
    return (b==n);
}

int main(){
    int numbers[4];
     cout << "fibo= ";
        for(int i=0;i<4;i++){
            cin>>numbers[i];
        }
    for(int i=0;i<4;i++){
         if(isFibonacci(numbers[i]))
        cout<<numbers[i]<<" is a Fibonacci member.\n";
    else
        cout<<numbers[i]<<" is not a Fibonacci member.\n";
    }
    return 0;
}

