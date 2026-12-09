#include <bits/stdc++.h>
using namespace std;
int main (){
    int n=153,t=n,s=0;
    while(t){
        int d=t%10;
        s+=d*d*d;
        t/=10;
    }
    cout << (s == n ? "Yes" : "No");
}
