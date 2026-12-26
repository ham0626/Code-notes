#include<bits/stdc++.h>
using namespace std;
int n,m;
int mapp[45][45];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(mapp,0x3f3f3f3f,sizeof(mapp));
    cin>>n>>m;
    for(int i=1;i<=n;i++) mapp[i][i]=0;
    for(int i=1;i<=m;i++){
        int a,b;
        cin>>a>>b;
        mapp[a][b]=mapp[b][a]=1;
    }
    for(int k=1;k<=n;k++){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                mapp[i][j]=min(mapp[i][k]+mapp[k][j],mapp[i][j]);
            }
        }
    }
    int k;
    cin>>k;
    while(k--){
        int u,v;
        cin>>u>>v;
        for(int i=1;i<=n;i++) 
        if(mapp[v][i]+mapp[i][u]==mapp[u][v]) cout<<i<<" ";
        cout<<'\n';
    }
    return 0;
}