#include <iostream>
using namespace std;
int main (){
    int num;
    cin>>num;
    int rev=0;
    while(num){
        rev=rev*10+num%10;
num/=10;
    }
    cout<<rev;
}
