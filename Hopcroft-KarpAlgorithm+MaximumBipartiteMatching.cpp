#include <bits/stdc++.h>
using namespace std;
int n,m,L[1005],R[1005],d[1005];
vector<int> g[1005];
bool bfs(){
    queue<int>q;
    for(int i=1;i<=n;i++)
    if(!L[i]) d[i]=0,q.push(i);
    else d[i]=-1;

    bool ok=0;
    while(!q.empty()){
        int u=q.front();q.pop();
        for(int v:g[u]){
            if(!R[v]) ok=1;
            else if(d[R[v]]<0)
            d[R[v]]=d[u]+1,q.push(R[v]);
        }
    }
    return ok;
}
bool dfs(int u){
    for(int v:g[u])
    if(!R[v]|| (d[R[v]]==d[u]+1 && dfs(R[v]))){
        L[u]=v;
        R[v]=u;
        return 1;
    }
    d[u]=-1;
    return 0;
}
int main (){
    cin>>n>>m;
    for(int i=0,u,v;i<m;i++)
    cin>>u>>v,g[u].push_back(v);
    int ans=0;
    while(bfs())
    for(int i=1;i<=n;i++)
    if(!L[i]&& dfs(i)) ans++;
    cout<<ans;
}
