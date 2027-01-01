#include<bits/stdc++.h>
using namespace std;
int n;
int mapp[35][35];
int dx[4]={-1,1,0,0},dy[4]={0,0,1,-1};
queue<int> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
        cin>>mapp[i][j];
    for(int i=1;i<=n;i++){
        if(mapp[n][i]==0) q.push(n*(n+1)+i);
        if(mapp[i][n]==0) q.push(i*(n+1)+n);
        if(mapp[i][1]==0) q.push(i*(n+1)+1);
        if(mapp[1][i]==0) q.push(n+1+i);
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        int x=u/(n+1);
        int y=u%(n+1);
        mapp[x][y]=-1;
        for(int i=0;i<=3;i++){
            int nx=x+dx[i];
            int ny=y+dy[i];
            if(nx<1||nx>n||ny<1||ny>n) continue;
            if(mapp[nx][ny]==0) q.push(nx*(n+1)+ny);
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            if(mapp[i][j]==-1) cout<<"0 ";
            else if(mapp[i][j]==1) cout<<"1 ";
            else cout<<"2 ";
        }
        cout<<'\n';
    }
    return 0;
}