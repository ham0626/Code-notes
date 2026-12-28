#include<bits/stdc++.h>
using namespace std;
int n,m;
int mapp[505][505];
int fa[260000];
int dx[4]={0,0,1,-1},dy[4]={1,-1,0,0};
int find(int x){
    if(x==fa[x]) return x;
    else return fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(mapp,-1,sizeof(mapp));
    cin>>n>>m;
    int ans=0;
    for(int i=1;i<=n*(n+2);i++) fa[i]=i;
    for(int i=1;i<=m;i++){
        int c,x,y;
        cin>>c>>x>>y;
        mapp[x][y]=c;
        ans++;
        for(int k=0;k<=3;k++){
            int nx=x+dx[k];
            int ny=y+dy[k];
            if(nx<1||nx>n||ny<1||ny>n) continue;
            if(mapp[nx][ny]==mapp[x][y]){
                int u1=x*(n+1)+y;
                int u2=nx*(n+1)+ny;
                if(find(u1)!=find(u2)){
                fa[find(u1)]=fa[find(u2)];
                ans--;
                }
            }
        }
        cout<<ans<<'\n';
    }
    return 0;
}