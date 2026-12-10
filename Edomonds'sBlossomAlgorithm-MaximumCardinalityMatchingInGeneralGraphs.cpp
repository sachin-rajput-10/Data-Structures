#include <bits/stdc++.h>
using namespace std;
const int N=1005;
vector<int>g[N];
int match[N],p[N],base[N];
bool used [N],blossom[N];
int n;
int lca(int a, int b){
    bool seen[N]={};
    while(true){
        a=base[a];
        seen[a]=true;
        if(match[a]==-1)break;
        a=p[match[a]];
    }
    while(true){
        b=base[b];
        if(seen[b]) return b;
        b=p[match[b]];
    }
}

void mark(int v,int b,int child){
    while(base[v]!=b){
      
       blossom[base[v]]=
        blossom[base[match[v]]]=true;
        p[v]=child;
        child=match[v];
        v=p[match[v]];
    }
}
int findPath(int root){
    fill(used,used+n,false);
    fill(p,p+n,-1);
    iota(base,base+n,0);
    queue<int> q;
    q.push(root);
    used[root]=true;

    while(!q.empty()){
        int v=q.front();q.pop();
        for(int u : g[v]){
            if(base[v]==base[u]||match[v]==u)
            continue;
            if(u==root||(match[u]!=-1 &&p[match[u]]!=-1)){
                int cur=lca(v,u);
                fill(blossom,blossom+n,false);
                mark(v,cur,u);
                mark(u,cur,v);
                for(int i=0;i<n;i++)
                if(blossom[base[i]]){
                    base[i]=cur;
                    if(!used[i])
                    used[i]=true,q.push(i);
                }
            }
            else if (p[u]==-1){
                p[u]=v;
                if(match[u]== -1)
                return u;
                u=match[u];
                used[u]=true;
                q.push(u);
            }
        }
    }
    return -1;
}
int main (){
    cin>>n;
    int m;cin>>m;
    while(m--){
        int u,v;
        cin>>u>>v;
        --u;--v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    fill (match,match+n,-1);
    int ans =0;
    for(int i=0;i<n;i++){
        if(match[i]==-1){
            int v=findPath(i);
            if(v==-1)continue;
            ans++;
            while(v!=-1){
                int pv=p[v];
                int nvv=(pv==-1?-1: match[pv]);
                match[v]=pv;
                if(pv!=-1)
                match[pv]=v;
            v = nvv;
            }
        }
    }
    cout<<ans<<'\n';
}
