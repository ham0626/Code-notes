#include<bits/stdc++.h>
using namespace std;
int n,m;
int head[155];
int matchin[155];//入(从哪个点出来的)
int matchout[155];//出 去了哪里
//孤立点in out都=0
//起点in=0
//终点out=0
bool vis[155];
struct Node{
    int fro,to,nxt;//边
}edge[6005];
bool dfs(int u){//出度
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(vis[v]==true) continue;
        vis[v]=true;
        if(matchin[v]==0||dfs(matchin[v])==true){
            matchin[v]=u;
            matchout[u]=v;
            return true;
        }
    }
    return false;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int cnt=1;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        edge[cnt].fro=u,edge[cnt].to=v;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
    }
    for(int i=1;i<=n;i++){
        memset(vis,0,sizeof(vis));
        dfs(i);
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        if(matchin[i]==0){//新起点
            ans++;
            cout<<i<<" ";
            for(int j=matchout[i];j;j=matchout[j])
                cout<<j<<" ";
            cout<<'\n';
        }
    }
    cout<<ans;
    return 0;
}