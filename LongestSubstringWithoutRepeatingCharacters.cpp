#include <bits/stdc++.h>
using namespace std;
int main(){
    string s="abcabcbb";
    int l=0,ans=0;
    vector<int>v(256,-1);
    for(int r=0;r<s.size();r++){
        l=max(1,v[s[r]]+1);
        v[s[r]]=r;
        ans=max(ans,r-l+1);
    }
    cout<<ans;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
}
