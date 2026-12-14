#include <bits/stdc++.h>
using namespace std;
const int N =400005;
struct State{
    int next[26]={};
    int link=-1;
    int len =0;
    int occ=0;

};
State st[N];
int sz,last;
void init(){
    sz=1;
    last=0;
    st[0].link=-1;
}
void extend(char c){
    int x=c-'a';
    int cur=sz++;
    st[cur].len=st[last].len+1;
    st[cur].occ=1;
    int p=last;
    while(p!=-1&& !st[p].next[x]){
        st[p].next[x]=cur;
        p=st[p].link;
    }
    if(p==-1){
        st[cur].link=0;
    }else{
        int q=st[p].next[x];
        if(st[p].len+1==st[q].len){
            st[cur].link=q;
        }else{
            int clone=sz++;
            st[clone]=st[q];
            st[clone].len=st[p].len+1;
            st[clone].occ=0;
            while(p!=-1&&st[p].next[x]==q){
                st[p].next[x]=clone;
                p=st[p].link;
            }
            st[q].link=st[cur].link=clone;
        }
    }
    last=cur;
}
void propagateOccurences(){
    vector<int>cnt(N),order(sz);
    for(int i=0;i<sz;i++)
    cnt[st[i].len]++;
    for(int i=1;i<N;i++)
    cnt[i]+=cnt[i-1];
    for(int i=sz-1;i>=0;i--)
    order[--cnt[st[i].len]]=i;
    for(int i=sz-1;i>0;i--){
        int v=order[i];
        st[st[v].link].occ += st[v].occ;
    }
}
long long distinctSubstrings(){
    long long ans=0;
    for(int i=1;i<sz;i++){
        ans+=st[i].len-st[st[i].link].len;
    }
    return ans;
}
int longestRepeatedSubstring(){
    int ans=0;
    for(int i=1;i<sz;i++){
        if(st[i].occ>=2)
        ans=max(ans,st[i].len);
    }
    return ans;
}
int countOccurrences(const string&s){
    int v=0;
    for(char c:s){
        int x=c-'a';
        if(!st[v].next[x])
        return 0;
        v=st[v].next[x];
    }
    return st[v].occ;
}
int main (){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin>>s;
    init();
    for(char c:s)
    extend(c);
void propagateOccurrences();
    cout<<"States"<<sz<<'\n';
    cout<<"ADistinct Substring"<<distinctSubstrings()<<'\n';
    cout<<"Longest Repeated Substring Length"<<longestRepeatedSubstring()<<'\n';
    int q;
    cin>>q;
    while(q--){
        string p;
        cin>>p;
        cout<<countOccurrences(p)<<'\n';
    }
    return 0;
}
