#include <bits/stdc++.h>
using namespace std;
const int N=100005;
int
L[N*20],R[N*20],S[N*20],root[N],tot;
vector<int>a,c;
int update(int p,int l,int r,int x){
    int q=++tot;
    L[q]=L[p];R[q]=R[p];S[q]=S[p]+1;
    if(l==r) return q;
    int m=(l+r)/2;
    if(x<=m) L[q]=update(L[p],l,m,x);
    else R[q]=update(R[p],m+1,r,x);
    return q;
}
int kth(int u,int v,int l,int r,int k){
    if(l==r) return l;
    int cnt=S[L[v]]-S[L[u]],m=(l+r)/2;
    if(k<=cnt) return kth(L[u],L[v],l,m,k);
    return kth(R[u],R[v],m+1,r,k-cnt);
}
int main (){
    a={7,2,9,1,5,3};
    c=a;
    sort(c.begin(),c.end());
    c.erase(unique(c.begin(),c.end()),c.end());

    int n=a.size(),m=c.size();
    for(int i=0;i<n;i++){
        int x=lower_bound(c.begin(),c.end(),a[i])-c.begin()+1;
        root[i+1]=update(root[i],1,m,x);
    }
    int l=2,r=5,k=2;
    cout<<c[kth(root[l-1],root[r],1,m,k)-1];
}
