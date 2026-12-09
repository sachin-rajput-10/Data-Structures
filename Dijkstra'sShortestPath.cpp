#include <bits/stdc++.h>
using namespace std;
int main (){
    int n=5;
    vector<vector<pair<int,int>>>g(n);
    g[0]={{1,4},{2,1}};
    g[2]={{1,2},{3,5}};
    g[1]={{3,1}};
    g[3]={{4,3}};
    vector<int>d(n,INT_MAX);
    priority_queue<pair<int,int>,
vector<pair<int,int>>,
greater<pair<int,int>>>pq;
d[0]=0;
pq.push({0,0});
while(!pq.empty()){
    auto p=pq.top();int dist=p.first,u=p.second;
    pq.pop();
    if(dist>d[u])continue;
  for(auto edge:g[u]){int v=edge.first,w=edge.second;
        if(d[u]+w<d[v]){
            d[v]=d[u]+w;
            pq.push({d[v],v});
        }
    }

}
for(int x:d)
cout<<x<<" ";
}
