#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+5;
int n,m;
int head[MAXN],dp[MAXN];
struct Node{
    int fro,to,nxt;
}edge[MAXN];
void dfs(int u){
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(dp[u]>dp[v]){
            dp[v]=dp[u];
            dfs(v);
        }
    }
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int cnt=1;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        edge[cnt].fro=v,edge[cnt].to=u;
        edge[cnt].nxt=head[v];
        head[v]=cnt;
        cnt++;
    }
    for(int i=1;i<=n;i++) dp[i]=i;
    for(int i=n;i>=1;i--){
        if(dp[i]==i) dfs(i);
    }
    for(int i=1;i<=n;i++) cout<<dp[i]<<" ";
    return 0;
}