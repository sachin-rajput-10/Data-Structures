#include <bits/stdc++.h>
using namespace std;
void solve (int r,int n,vector<string>&b,vector<vector<string>>&ans,vector<int>&c,vector<int>&d1,vector<int>&d2){
    if(r==n){
        ans.push_back(b);return;
    }
    for(int j=0;j<n;j++){
        if(c[j]||d1[r-j+n-1]||d2[r+j])continue;
        b[r][j]='Q';
        c[j]=d1[r-j+n-1]=d2[r+j]=1;
        solve (r+1,n,b,ans,c,d1,d2);
        b[r][j]='.';
        c[j]=d1[r-j+n-1]=d2[r+j]=0;
    }
}
int main (){
    int n=4;
    vector<string>b(n,string(n,'.'));
    vector<vector<string>>ans;
    vector<int>c(n),d1(2*n),d2(2*n);
    solve(0,n,b,ans,c,d1,d2);
    cout<<ans.size();
}
