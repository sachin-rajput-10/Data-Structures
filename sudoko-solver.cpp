#include <bits/stdc++.h>
using namespace std;

bool solve(vector<vector<char>>&b){
    for(int i=0;i<9;i++)
    for(int j=0;j<9;j++)
    if(b[i][j]=='.'){
        for(char c='1';c<='9';c++){
            bool ok=1;
            for(int k=0;k<9;k++)
                if(b[i][k]==c||b[k][j]==c||
                b[i/3*3+k/3][j/3*3+k%3]==c) ok=0;
            if(ok){
                b[i][j]=c;
                if(solve(b)) return 1;
                b[i][j]='.';
            }
        }
        return 0;
    }
    return 1;
}

int main(){
    vector<vector<char>> b(9,vector<char>(9));
    for(auto &r:b) for(auto &c:r) cin>>c;
    solve(b);
    for(auto r:b){
        for(char c:r) cout<<c<<" ";
        cout<<"\n";
    }
}
