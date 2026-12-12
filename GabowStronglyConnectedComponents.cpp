#include <bits/stdc++.h>
using namespace std;
struct Gabow{
    int n,timer=0;
    vector<vector<int>> g;
    vector<int>pre,comp,S,P;
    vector<bool> active;
    Gabow(int n): n(n),g(n),pre(n,-1),
    comp(n,-1),active(n,false){}
    void addEdge(int u,int v){
        g[u].push_back(v);
    }
    void dfs(int v){
        pre[v]=timer++;
        S.push_back(v);
        P.push_back(v);
        active[v]=true;

        for(int u : g[v]){
            if(pre[u]==-1)
            dfs(u);
            else if(active[u]){
                while(pre[P.back()]>pre[u])
                P.pop_back();
            }
        }
        if(P.back()==v){
            P.pop_back();
            while(true){
                int u=S.back();
                S.pop_back();
                active[u]=false;
                comp[u]=v;if(u==v)break;
            }
        }
    }
    void solve(){
        for(int i=0;i<n;i++)
        if(pre[i]==-1)
        dfs(i);
    }
};
int main (){
    Gabow scc(6);
    scc.addEdge(0,1);
    scc.addEdge(1,2);
    scc.addEdge(2,0);
    scc.addEdge(2,3);
    scc.addEdge(3,4);
    scc.addEdge(4,5);
    scc.addEdge(5,3);
scc.solve();
for(int i=0;i<6;i++)
cout<<"Node"<<i<<"->Component"<<scc.comp[i]<<'\n';
}
