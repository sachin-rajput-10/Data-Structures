#include <bits/stdc++.h>
using namespace std;
struct Node{
    int val;
    Node*left,*right;
    Node(int x): val(x),left(NULL),right(NULL){}
};
void serialize(Node* root,string &s){
    if(!root){
        s+="# ";
        return;
    }
    s+=to_string(root->val)+" ";
    serialize(root->left,s);
    serialize(root->right,s);
}
Node*
deserialize(vector<string>&v,int &i){
    if(i>=v.size())
    return NULL;
    if(v[i]=="#"){
        i++;
        return NULL;
    }
    Node* root=new Node(stoi(v[i++]));
    root->left=deserialize(v,i);
    root->right=deserialize(v,i);
    return root;
}
int main (){
    Node* root=new Node(1);
    root->left=new Node(2);
    root->right=new Node(3);
      root->right->left=new Node(4);
      root->right->right = new Node(5);
      string s;
      serialize(root , s);
      cout<<"Serialize"<<s<<"\n";
      stringstream ss(s);
      vector<string>v;
      string x;
      while(ss>>x) v.push_back(x);
      int i=0;
      Node* ans=deserialize(v,i);

      string result;
      serialize(ans,result);
      cout<<"Restored: "<<result;

}
