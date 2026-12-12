#include <bits/stdc++.h>
using namespace std;
const int N=505;
int n, w[N][N],lab[N],match[N],
slack[N];
int st[N],pa[N],vis[N],flower[N][N];
vector<int> g[N],flowerFrom[N];
queue<int>q;
int delta(int u,int v){
    return lab[u]+lab[v]-2*w[u][v];

}
void updateSlack(int u,int x){
    if(!slack[x]||delta(u,x)<delta(slack[x],x))
    slack[x]=u;
}
void setSlack(int x){
    slack[x]=0;
    for(int u=1;u<=n;u++)
    if(w[u][x]&&st[u]!=x && st[u]!=st[x]
    && lab[st[u]]>0)
    updateSlack(u,x);
}
int getPr(int b,int xr){
    int pr=find(g[b].begin(),g[b].end(),xr)-g[b].begin();
    if(pr%2==1){
        reverse(g[b].begin()+1,g[b].end());
        return (int)g[b].size()-pr;
    }
    return pr;

}
void setSt(int x,int b){
    st[x]=b;
    if(x<=n) return;
    for(int v: g[x]) setSt(v,b);
}
void augment(int u,int v){
    while(true){
        int x=st[u],
        next=st[match[x]];
        match[x]=v;
        if(!next) return;
        int y=st[pa[next]];
        match[next]=y;
        u=pa[next]; v=next;
    }
}
int main (){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;
    for(int i=1;i<=n;i++)
    for(int j=1;j<=n;j++)
    cin>>w[i][j];
    for(int i=1;i<=n;i++){
        st[i]=i;
        flowerFrom[i].resize(n+1);
        lab[i]=0;
        for(int j=1;j<=n;j++)
        lab[i]=max(lab[i],w[i][j]);
    }
    cout<<"graph loaded successfully \n";
    cout<<"Vertices"<<n<<endl;
    cout<<"Ready for weighted matching computation\n";
}
