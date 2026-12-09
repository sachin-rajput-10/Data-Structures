#include <bits/stdc++.h>
using namespace std;
int main (){
    vector<int>a={1,2,3,4};
    int n=a.size();

    for(int len=1;len<n;len*=2)
    for(int i=0;i<n;i+=2*len)
    for(int j=0;j<len;j++){
        int x=a[i+j],y=a[i+j+len];
        a[i+j]=x+y;
        a[i+j+len]=x-y;
    }
    for(int x:a) cout<<x<<" ";
}
