#include <bits/stdc++.h>
using namespace std;
const int INF =1e9;
struct Edge{
    int u,v,w;

};
int directedMST(int n,int root,vector<Edge>edges){
    int ans=0;
    while(true){
        vector<int> in(n,INF), pre(n,-1);
        for(auto &e:edges){
            if(e.u!=e.v && e.w<in[e.v]){
                in[e.v]=e.w;
                pre[e.v]=e.u;
            }
        }
        in[root]=0;
        for(int i=0;i<n;i++)
        if(in[i]==INF)return-1;
        int cnt =0;
        vector<int> id(n,-1),vis(n,-1);
        for(int i=0;i<n;i++){
            ans+=in[i];
            int v=i;
            while(vis[v]!=i&&id[v]==-1 && v!=root){
                vis[v]=i;
                v=pre[v];
            }
            if(v !=root && id[v]==-1){
                for(int u =pre[v];
                u!=v; u=pre[u])
                id[u]=cnt;
                id[v]=cnt++;
            }
        }
        if(cnt==0)break;
        for(int i=0;i<n;i++)
        if(id[i]==-1) id[i]=cnt++;
        vector<Edge>nextEdges;
        for(auto &e: edges){
            int u=id[e.u], v=id[e.v];
            int w=e.w;
            if(u!=v)
            nextEdges.push_back({u,v,w-in[e.v]});

        }
        root=id[root];
        n=cnt;
        edges=move(nextEdges);
    }
    return ans;
}
int main (){
    int n=5,root=0;
    vector<Edge>edges={
        {0,1,10},
        {0,2,10},{1,2,2},{2,1,1},{1,3,4},{2,3,3},{3,4,2},{4,2,5}
    };
    cout<<"Minimum Arborescence Cost"<< directedMST(n,root,edges)<<'\n';
    return 0;
}
