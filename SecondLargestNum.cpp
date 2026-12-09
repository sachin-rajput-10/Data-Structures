#include <bits/stdc++.h>
using namespace std;
int main (){
    int a[]={10,20,5,40,30};
    int mx=INT_MIN , s=INT_MIN;
    for(int x:a){
        if(x>mx) s=mx,mx=x;
        else if (x>s && x!=mx) s=x;
    } 
cout<<s;
}
