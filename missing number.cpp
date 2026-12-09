#include <bits/stdc++.h>
using namespace std;
int main (){
    int a[]={1,2,3,5,6};
    int n=6,s=n*(n+1)/2;
    for(int x:a) s-=x;
    cout<<s;
}
