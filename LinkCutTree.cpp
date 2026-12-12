#include <bits/stdc++.h>
using namespace std;
struct LCT{
    struct Node{
        int ch[2]{},p=0;
        bool rev=false;
    };
    vector<Node> t;
    LCT(int n): t(n+1){}
    bool root(int x){
        int p=t[x].p;
        return !p|| (t[p].ch[0]!=x&& t[p].ch[1]!=x);
    }
    void push(int x){
        if(!t[x].rev)return;
        swap(t[x].ch[0],t[x].ch[1]);
        for(int c:t[x].ch)
        if(c) t[c].rev^=1;
        t[x].rev=false;
    }
    void rotate(int x){
        int p=t[x].p,q=t[p].p;
       int d = (t[p].ch[1] == x);
        if(!root(p))int g = t[p].p;int g = t[p].p;
   t[g].ch[t[g].ch[1]==p]=x;
t[x].p=g;
t[p].ch[d]=t[x].ch[d^1];
if(t[x].ch[d^1])
t[t[x].ch[d^1]].p=p;
t[x].ch[d^1]=p;
t[p].p=x;
    }
    void splay(int x){
        vector<int>st{x};
        for(int y=x;!root(y);)
        st.push_back(y=t[y].p);
        for(int i=(int)st.size()-1;i>=0;i--)
push(st[i]);
while(!root(x)){
    int p =t[x].p,g=t[p].p;
    if(!root(p))
    rotate((t[p].ch[1]==x)==(t[g].ch[1]==p)? p:x);
    rotate(x);
}    }
void access(int x){
    int last=0;
    for(int y=x;y;y=t[y].p){
        splay(y);
        t[y].ch[1]=last;
        last=y;
    }
    splay(x);
}
void makeroot(int x){
    access(x);
    t[x].rev^=1;
}
int findroot(int x){
    access(x);
    while(true){
        push(x);
        if(!t[x].ch[0]) break;
        x=t[x].ch[0];
    }
    splay(x);
    return x;
}
void link(int x,int y){
    makeroot(x);
    if(findroot(y)!=x) t[x].p=y;
}
void cut(int x,int y){
    makeroot(x);
    access(y);
    if(t[y].ch[0]==x&&! t[x].ch[1]){
        t[y].ch[0]=0;
        t[x].p=0;
    }
}
bool connected(int x,int y){
    return findroot(x)== findroot(y);
}
};
int main (){
    LCT lct(5);
    lct.link(1,2);
    lct.link(2,3);
    lct.link(3,4);
    cout<<lct.connected(1,4)<<'\n';
    lct.cut(2,3);
    cout<<lct.connected(1,4)<<'\n';
}
