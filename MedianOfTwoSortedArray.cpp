#include <bits/stdc++.h>
using namespace std;
double findMedian(vector<int>& a,vector<int>&b){
    if(a.size()>b.size())return findMedian(b,a);
    int m=a.size(),n=b.size(),l=0,r=m;
    while(l<=r){
        int i=(l+r)/2,j=(m+n+1)/2-i;
        int x=i?a[i-1]:INT_MIN , y=i<m?
        a[i]:INT_MAX;
        int z=j?b[j-1]:INT_MIN,w=j<n?b[j]:INT_MAX;
        if(x<=w&&z<=y)
        return (m+n)%2? max(x,z):(max(x,z)+min(y,w))/2.0;
        if(x>w)r=i-1;
        else l=i+1;

    }
    return 0;
}
int main (){
    vector<int> a={1,3};
    vector<int> b={2};
    cout<<"Median"<<findMedian(a,b)<<endl;
    return 0;
}
