#include <bits/stdc++.h>
using namespace std;
struct E{int v,rev,cap,cost;};
vector<E> g[1005];
void add(int u,int v,int c,int w){
    g[u].push_back({v,(int)g[v].size(),c,w});
    g[v].push_back({u,(int)g[u].size()-1,0,-w});
}
int main (){
    int n,m,s,t;
    cin>>n>>m>>s>>t;
    while(m--){
        int u,v,c,w;
        cin>>u>>v>>c>>w;
        add(u,v,c,w);
    }
    int flow=0,cost=0,INF=1e9;
    while(true){
        vector<int>d(n+1,INF),pv(n+1),pe(n+1);
        d[s]=0;
        for(int k=0;k<n-1;k++)
        for(int u=1;u<=n;u++)
        for(int i=0;i<g[u].size();i++){
            auto e=g[u][i];
            if(e.cap&&d[u]<INF && d[e.v]>d[u]+e.cost){
                d[e.v]=d[u]+e.cost;
                pv[e.v]=u;
                pe[e.v]=i;
            }
        }
        if(d[t]==INF) break;
        int f=INF;
        for(int v=t;v!=s;v=pv[v])
        f=min(f,g[pv[v]]
        [pe[v]].cap);
        for(int v=t;v!=s;v=pv[v]){
            auto &e=g[pv[v]][pe[v]];
            e.cap-=f;
            g[v][e.rev].cap+=f;
        }
        flow+=f;
        cost+=f*d[t];
    }
    cout<<"Maximaum Flow"<<flow<<endl;
    cout<<"Minimum Cost"<<cost;
}
