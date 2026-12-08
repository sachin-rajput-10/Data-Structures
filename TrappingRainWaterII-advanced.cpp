#include <bits/stdc++.h>
#include <tuple>
using namespace std;

int trapRainWater(vector<vector<int>>&heightMap){
    int m=heightMap.size();
    int n=heightMap[0].size();
    vector<vector<bool>>visited(m,vector<bool>(n,false));

    if(m<3||n<3)
    return 0;
    priority_queue<tuple<int,int,int>,
    vector<tuple<int,int,int> >,
    greater<tuple<int,int,int>>>pq;

   
    for(int i=0;i<m;i++){
        pq.push(make_tuple(heightMap[i][0],i,0));
        pq.push(make_tuple(heightMap[i][n-1],i,n-1));
        visited[i][0]=true;
        visited[i][n-1]=true;
    }
    for(int j=1;j<n-1;j++){
        pq.push(make_tuple(heightMap[0][j],0,j));
        pq.push(make_tuple(heightMap[m-1][j],m-1,j));
        visited[0][j]=true;
        visited[m-1][j]=true;
    }
    int water=0;
    int dx[]={-1,1,0,0};
    int dy[]={0,0,-1,1};
    while(!pq.empty()){
        tuple<int,int,int>current =pq.top();
        pq.pop();
        int h=get<0>(current);
        int x=get<1>(current);
        int y=get<2>(current);
        for(int k=0;k<4;k++){
            int nx=x+dx[k];
            int ny=y+dy[k];
            if(nx<0||ny<0||nx>=m||ny>=n||visited[nx][ny])
            continue;
            visited[nx][ny]=true;
            water +=max(0,h-heightMap[nx][ny]);
            pq.push(make_tuple(max(h,heightMap[nx][ny]),nx,ny));
        }
    }
    return water;
}

int main (){
    int m,n;
    cout<<"Enter rows and columns";
    cin>>m>>n;

    vector<vector<int>>heightMap(m,vector<int>(n));
    cout<<"Enter height map\n";

    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            cin>>heightMap[i][j];
        }
    }
    cout<<"Total trapped water "<<trapRainWater(heightMap)<<endl;
    return 0;
}









a
