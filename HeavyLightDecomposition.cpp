#include <bits/stdc++.h>
using namespace std;
const int N =200005;
vector<int> adj[N];
int parent[N],depth[N],sz[N];
int heavy[N],head[N],pos[N];
long long val[N],base[N];
 int cur=0;
 struct SegmentTree{
    long long tree[4*N];
    void build(int node ,int l,int r){
        if(l==r){
            tree[node]=base[l];
            return;
        }
        int mid =(l+r)/2;
        build(node*2,l,mid);
        build(node*2+1,mid+1,r);
        tree[node]=tree[node*2]+tree[node*2+1];
    }
    void update(int node,int l,int r,int idx,long long v){
        if(l==r){
            tree[node]=v;
            return;
        }
        int mid=(l+r)/2;
        if(idx<=mid)
        update(node*2,l,mid,idx,v);
        else
        update(node*2+1,mid+1,r,idx,v);
        tree[node]= tree[node*2]+tree[node*2+1];
    }
    long long query(int node,int l,int r,int ql,int qr){
        if(qr<l||r<ql)return 0;
        if(ql<=l&& r<=qr)
        return tree[node];
        int mid=(l+r)/2;
        return query(node*2,l,mid,ql,qr)+query(node*2+1,mid+1,r,ql,qr);
    }
 }seg;
 int dfs(int u,int p){
    parent[u]=p;
    sz[u]=1;
    int mx=0;
    for(int v: adj[u]){
        if(v==p)continue;
        depth[v]=depth[u] +1;
        int s=dfs(v,u);
        sz[u]+=s;
        if(s>mx){
            mx=s;
            heavy[u]=v;
        }
    }
    return sz[u];
 }
void decompose(int u,int h){
    head[u]=h;
    pos[u]=++cur;
    base[cur]=val[u];
    if(heavy[u])
    decompose(heavy[u],h);
    for(int v: adj[u]){
        if(v!=parent[u]&& v!=heavy[u])
        decompose(v,v);
    }
}
long long queryPath(int u,int v){
    long long ans=0;
    while(head[u]!=head[v]){
        if(depth[head[u]]<depth[head[v]])
        swap(u,v);
        ans+= seg.query(1,1,cur,pos[head[u]],pos[u]);
        u=parent[head[u]];
    }
    if(depth[u]>depth[v])
    swap(u,v);
    ans+=seg.query(1,1,cur,pos[u],pos[v]);
    return ans;
}
void updateNode(int u,long long x){
    val[u]=x;
    seg.update(1,1,cur,pos[u],x);
}
int main (){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,q;
    cin>>n>>q;
    for(int i=1;i<=n;i++)
    cin>>val[i];
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(1,0);
    decompose(1,1);
    seg.build(1,1,n);
    while(q--){
        int type,u;
        cin>>type>>u;
        if(type==1){
            long long x;
            cin>>x;
            updateNode(u,x);
        }
        else{
            int v;
            cin>>v;
            cout<<queryPath(u,v)<<'\n';
        }
    }
    return 0;
}
