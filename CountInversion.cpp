#include <bits/stdc++.h>
using namespace std;
long long mergeSort(vector <int>& arr,
int low , int high){
    if(low>=high ) return 0;
        int mid =low +(high -low )/2;
        long long count = 0;
        count += mergeSort(arr,low,mid);
        count+= mergeSort(arr,mid+1,high);

        vector<int>temp;
        int i=low,j=mid+1;
        while(i<=mid&& j<=high){
            if(arr[i]<=arr[j]){
                temp.push_back(arr[i++]);
              }  else{
                    temp.push_back(arr[j++]);
                    count+= (mid-i+1);
                }
            }
            while(i<=mid){
                temp.push_back(arr[i++]);
            }
            while(j<=high){
                temp.push_back(arr[j++]);
            }
            for(int k = low;k<=high; k++){
                arr[k ] =temp[k-low];
            }
            return count;
        }

    int main (){
            int n;
            cin>>n;
            vector<int>arr(n);
            for(int i=0;i<n;i++){
                cin>>arr[i];
            }
            cout<<mergeSort(arr,0,n-1)<<endl;
        }
       
    

