#include <bits/stdc++.h>
using namespace std;
struct RollbackDSU {
    vector<int> p,sz;
    vector<pair<int,int>> history;
    int components;
    RollbackDSU(int n): p(n+1),
    sz(n+1,1),components(n){
        iota(p.begin(),p.end(),0);
    }
    int find(int x){
        while(x!=p[x]) x=p[x];
        return x;

    }
    void unite(int a,int b){
        a=find(a);
        b=find(b);
        if(a==b) return;
        if(sz[a]<sz[b]) swap(a,b);
        history.push_back({b,sz[a]});
        p[b]=a;
        sz[a]+=sz[b];components--;
    }
    int snapshot(){
        return history.size();
    }
    void rollback(int snap){
        while((int )history.size()>snap){
            
          int b = history.back().first;
int oldSize = history.back().second;
history.pop_back();

int a = p[b];
p[b] = b;
sz[a] = oldSize;
            components++;
        }
    }

    bool connected(int a,int b){
        return find(a)==find(b);
    }
};
struct Edge{
    int u,v;

};
struct Operation{
    char type;
    int id=0,u=0,v=0;
};
struct Active{
    int start,u,v;
};
int q;
vector<vector<Edge>>seg;
vector<Operation>ops;
vector<string>answers;
void addInterval(int node,int l,int r,int ql,int qr,Edge e){
    if(ql>=r|| qr<=l)return;
    if(ql<=l&&r<=qr){
        seg[node].push_back(e);
        return;
    }
    int mid=(l+r)/2;
    addInterval(node*2,l,mid,ql,qr,e);
    addInterval(node*2+1,mid,r,ql,qr,e);

}
void solve(int node,int l,int r,RollbackDSU &dsu){
    int snap=dsu.snapshot();
    for(auto e:seg[node])
    dsu.unite(e.u,e.v);
    if(r-l==1){
        auto op=ops[l];
        if(op.type=='?')
        answers.push_back(
            dsu.connected(op.u,op.v)?"YES":"No"
        );
        if(op.type=='#')
        answers.push_back(to_string(dsu.components));
    }
    else{
        int mid=(l+r)/2;
        solve(node*2,l,mid,dsu);
        solve(node*2+1,mid,r,dsu);
    }
    dsu.rollback(snap);
}
int main (){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n>>q;
    if(q==0)return 0;
    seg.resize(4*q);
    ops.resize(q);
    map<int,Active>active;
    for(int i=0;i<q;i++){
        char type;
        cin>>type;
        ops[i].type=type;
        if(type=='+'){
            int id,u,v;
            cin>>id>>u>>v;
            ops[i].id=id;
            ops[i].u=u;
            ops[i].v=v;
            active[id]={i,u,v};
        }
        else if (type=='-'){
            int id;
            cin>>id;
            ops[i].id=id;
            auto e=active.at(id);

            addInterval(1,0,q,e.start,i,{e.u,e.v});
            active.erase(id);
        }
        else if(type=='?'){
            cin>>ops[i].u>>ops[i].v;
        }
    }
    for(auto it=active.begin();it!=active.end();++it) {
    auto e=it->second;
    addInterval(1,0,q,e.start,q,{e.u,e.v});
}
   
    RollbackDSU dsu(n);
    solve(1,0,q,dsu);
    for(auto&ans:answers)
    cout<<ans<<endl;
}
