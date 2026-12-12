#include <bits/stdc++.h>
using namespace std;
struct Node{
    Node* child[2]={};
};
void insert(Node* root,int x){
    for(int i=31;i>=0;i--){
        int b=(x>>i)&1;
        if(!root->child[b])
        root->child[b]=new Node();
        root =root->child[b];
    }
}
int query(Node* root,int x){
    int ans=0;
    for(int i=31;i>=0;i--){
        int b=(x>>i)&1;
        if(root->child[1-b]){
            ans|=(1<<i);
            root=root->child[1-b];
        }else root =root->child[b];
    }
    return ans;
}
int main (){
    vector<int> a={8,1,2,12,7,6};
    Node*root=new Node();
    insert(root,0);
    int prefix=0,ans=0;
    for(int x: a){
        prefix^=x;
        ans=max(ans,query(root,prefix));
        insert(root,prefix);
    }
    cout<<ans;
}
