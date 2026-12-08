#include <bits/stdc++.h>
using namespace std;
#define ll long long
class DSU{
    vector<int>parent;
    vector<int>sz;

    public:
    DSU(int n){
        parent.resize(n+1);
        sz.resize(n+1,1);
        for(int i=0;i<=n;i++){
            parent[i]=i;
        }
    }
    int FindParent(int node ){
        if(parent[node]==node)
        return node;
        return parent[node]=
        FindParent(parent[node]);
    }
    bool unite(int u,int v){
        u=FindParent(u);
        v=FindParent(v);
        if(u==v)
        return false;
        if (sz[u]<sz[v])
        swap(u,v);
        parent[v]=u;
        sz[u]+=sz[v];
        return true;
    }
};
struct Edge{
    int u,v;
    ll weight;
    bool operator<(const Edge& other)
    const{
        return weight<other.weight;
    }
};

class Network{
    int n;
    vector<Edge>edges;
    public:
    Network(int nodes){
        n=nodes;
    }
    void addConnection(int u,int v,ll w){
        edges.push_back({u,v,w});
    }
    void minimumCostNetwork(){
        sort(edges.begin(),edges.end());
        DSU dsu(n);
        ll totalCost=0;
int count =0;
cout<<"\nSelected Connections:\n";
for(auto edge : edges){
    if(dsu.unite(edge.u,edge.v)){
        totalCost +=edge.weight;
        count++;
        count<<edge.u<<edge.v<<edge.weight;
    }
}
if(count!=n-1){
    cout<<"network cannot connect"<<endl;
    return;
}
cout<<"min total cost"<<endl
<<totalCost<<endl;
cout<<"Total connection used "<<count<<endl;
    }};
int main (){
    int n,m;
    cout<<"Enter computers and connections ";
    cin>>n>>m;
    Network network(n);
    cout<<"Enter u,v and connection cose :\n";
    for(int i=0;i<m;i++){
        int u,v;
        ll w;
        cin>>u>>v>>w;
        network.addConnection(u,v,w);
    }
    network.minimumCostNetwork();
    return 0;
}

