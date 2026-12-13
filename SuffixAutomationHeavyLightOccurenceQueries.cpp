#include <bits/stdc++.h>
using namespace std;
struct State{
    int len=0,link=-1;
    long long cnt =0;
    map<char,int>next;

};
struct SuffixAutomaton {
    vector<State> st;
    int last=0;
    SuffixAutomaton(int n){
        st.reserve(2*n);
        st.push_back(State());
    }
    void extend(char c){
        int cur=st.size();
        st.push_back(State());
        st[cur].len=st[last].len+1;
        st[cur].cnt=1;
        int p=last;
        while(p!=-1&&!st[p].next.count(c)){
            st[p].next[c]=cur;
            p=st[p].link;
        }
        if(p==-1){
            st[cur].link=0;
        }else{int q=st[p].next[c];
        if(st[p].len+1==st[q].len){
            st[cur].link=q;
        }
    else{
        int clone=st.size();
        st.push_back(st[q]);
        st[clone].len=st[p].len+1;
        st[clone].len=st[p].len+1;
        st[clone].cnt=0;
        while(p!=-1&& st[p].next[c]==q){
            st[p].next[c]=clone;
            p=st[p].next[c]=clone;
            p=st[p].link;
        }
        st[q].link=st[cur].link=clone;
    }
    }
    last=cur;
    }
    void build(const string& s){
        for(char c: s) extend(c);
        vector<int>order(st.size());
        iota(order.begin(),order.end(), 0);
        sort(order.begin(),order.end(),[&](int a,int b){
            return st[a].len>st[b].len;
        });
        for(int v:order){
            if(st[v].link!=-1)
            st[st[v].link].cnt +=st[v].cnt;
        }
    }
    long long countOccurences(const string& p){
        int v=0;
        for(char c:p){
            if(!st[v].next.count(c))
            return 0;
            v=st[v].next[c];
        }
        return st[v].cnt;
    }
    int longestCommonSubstring(const string&  t){
        int v=0, len=0,best=0;
        for(char c:t){
            while(v&&! st[v].next.count(c)){
                v=st[v].link;
                len=st[v].len;
            }
            if(st[v].next.count(c)){
                v=st[v].next[c];
                len++;
            }else{
                v=0;
                len=0;
            }
            best=max(best,len);
        }
        return best;
    }
};
int main (){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin>>s;
    SuffixAutomaton sam(s.size());
    sam.build(s);

    int q;
    cin>>q;
    while(q--){
        string p;
        cin>>p;
        cout << sam.countOccurences(p) << '\n';
        string t;
        cin>>t;
        cout<<"Longest Common Substring : "<<sam.longestCommonSubstring(t)<<'\n';
}}
