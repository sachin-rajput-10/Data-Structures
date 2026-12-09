#include <bits/stdc++.h>
using namespace std;
int main (){
    vector<int> a={2,1,5,6,2,3};
    stack<int> s;
    int ans = 0,n=a.size();
    for(int i=0;i<=n;i++){
        int h=(i==n? 0: a[i]);
        while(!s.empty() && a[s.top()]>h ){
            int height =a[s.top()];
            s.pop();
            int width =s.empty()? i:i-s.top()-1;
            ans=max(ans,height *width);
        }
        s.push(i);
    }
    cout<<ans;
}
