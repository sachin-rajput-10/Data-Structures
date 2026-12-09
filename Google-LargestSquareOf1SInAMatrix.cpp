#include <bits/stdc++.h>
using namespace std;
int main (){
    vector <vector<int>>a={
        {1,0,1,1},
        {1,1,1,1},
        {1,1,1,1},
        {1,1,1,0}
    };
    int m=a.size(),n=a[0].size(),ans=0;
    vector<vector<int>>dp(m+1,vector<int>(n+1));
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            if(a[i-1][j-1]){
                dp[i][j]=1+min({
                    dp[i-1][j],
                    dp[i][j-1],
                    dp[i-1][j-1]
                });
                ans=max(ans,dp[i]
                [j]);
            }
         
        }
    }   cout<<ans;
}
