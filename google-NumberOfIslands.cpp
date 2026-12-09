#include <bits/stdc++.h>
using namespace std;

int main (){
    vector<vector<char>>g={
        {'1','1','0','0'},
         {'1','0','0','1'},
         {'0','0','1','1'},
         {'0','0','0','0'},
        

    };
    int m=g.size(),n=g[0].size(),ans=0;
    int dx[]={0,0,1,-1},dy[]={1,-1,0,0};
    function<void(int,int)>dfs=[&](int x, int y){
        if(x<0||y<0||x>=m||y>=n||g[x][y]!='1') return;
        g[x][y] ='0';
        for(int k=0;k<4;k++)
        dfs(x+dx[k],y+dy[k]);
    };
    for(int i=0;i<m;i++)
    for(int j=0;j<n;j++)
    if(g[i][j]=='1'){
        ans++;
        dfs(i,j);
    }
    cout<<ans;
}
