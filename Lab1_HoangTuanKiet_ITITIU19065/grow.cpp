#include <iostream>
using namespace std;

bool is_grow(int n){
    int preNum = 10;
    while(n>0){
        int currentNum = n%10;
        n/=10;
        if(currentNum>=preNum)
            return false;
        preNum = currentNum;
    }
    return true;
}   

int main(){
    int numbers[4];
    cout<<"grow ";
    for(int i=0; i<4; i++){
        cin>> numbers[i];
    }

    for(int i=0; i<4; i++){
        if(is_grow(numbers[i]))
            cout<<numbers[i]<<" is a growing number"<<endl;
        else
            cout<<numbers[i]<<" is not a growing number"<<endl;
    }
    return 0;
}
