#include<bits/stdc++.h>
using namespace std;
int dp[16][1<<16],n;
int cost[16][16];
int tsp(int u,int mask){
    if(mask==(1<<n)-1)
    return cost[u][0];
    int&ans=dp[u][mask];
    if(ans!= -1)return ans;

    ans=INT_MAX;
    for(int v=0;v<n;v++){
        if(!(mask&(1<<v)))
        ans=min(ans,cost[u][v]+tsp(v,mask |(1<<v)));
    }
    return ans;
}
int main (){
    cin>>n;;
    for(int i=0;i<n;i++)
    for(int j=0;j<n;j++)
    cin>>cost[i][j];
    memset(dp,-1,sizeof(dp));
    cout<<tsp(0,1);
}
