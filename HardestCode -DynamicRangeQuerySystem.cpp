#include <bits/stdc++.h>
using namespace std;

#define ll long long

class SegmentTree{

    int n;
    vector<ll> sumTree;
    vector<ll> maxTree;

    void build(int node, int start, int end,
    vector<ll>& arr){

        if(start == end){
            sumTree[node]=arr[start];
            maxTree[node]=arr[start];
            return;
        }

        int mid = (start+end)/2;

        build(2*node,start,mid,arr);
        build(2*node+1,mid+1,end,arr);

       
        sumTree[node]=
        sumTree[2* node]+
        sumTree[2*node+1];

        maxTree[node]=
        max(maxTree[2*node],
        maxTree[2*node+1]);
    }

    void update(int node,int start,int end,
    int idx,ll value){

        if(start == end) {
            sumTree[node]=value;
            maxTree[node ]= value;
            return ;
        }

        int mid =(start +end)/2;

        if(idx<=mid){
            update(2* node,start,mid,idx,value);
        }
        else {
            update(2*node+1,mid+1,end,idx,value);
        }

        sumTree[node]=
        sumTree[2*node] +
        sumTree[2*node+1];

        maxTree[node]=
        max(maxTree[2*node],
        maxTree[2*node+1]);
    }

    ll querySum(int node,int start,int end,
    int left,int right){

        if(right<start || end<left)
        return 0;

        if(left<= start && end<=right)
        return sumTree[node];

        int mid =(start+end)/2;

        ll a =querySum(2* node , start,mid,
            left,right);

            ll b = querySum(2* node +1,mid+1,end,
            left,right);

            return a+b;
 }

 ll queryMax(int node, int start,int end,
int left,int right){
   
    if(right<start|| end<left)
    return LLONG_MIN;

    if(left<=start&& end<=right)
    return maxTree[node];

    int mid =(start +end )/2;

    ll a =queryMax(2*node,start,mid,
    left,right);

    ll b =queryMax(2*node+1,mid+1,end,
    left,right);

    return max(a,b);
}

public:

SegmentTree(vector<ll>& arr){
n=arr.size();
sumTree.resize(4*n);
maxTree.resize(4*n);
build(1,0,n-1,arr);
}

void updatedValue(int idx,ll value){
    update(1,0,n-1,idx,value);
}

ll rangeSum(int left,int right){
    return querySum(1,0,n-1,left,right);
}

ll rangeMax(int left,int right){
    return queryMax(1,0,n-1,left,right);
}
};

int main (){
    
    int n,q;

    cout<<"Enter array size and queries:";
    cin>>n>>q;

    vector<ll> arr(n);

    cout<<"Enter array elements:\n";

    for(int i=0;i<n;i++){
        cin>>arr[i];
    }

    SegmentTree st(arr);

    cout<<"\nEnter queries:\n";

    while(q--){

        int type;
        cin>>type;

        if(type==1){
            int index;
            ll value ;
            cin>>index>>value;
            st.updatedValue(index-1,value);
        }

        else if(type == 2){
            int left,right;
            cin>>left>>right;
            cout<<st.rangeSum(left-1,right-1)
            <<"\n";
        }

        else if (type==3){
            int left,right;
            cin>>left>>right;
            cout<<st.rangeMax(left-1,right-1)
            <<"\n";
        }
    }

    return 0;
}
