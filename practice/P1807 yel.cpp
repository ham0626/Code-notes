#include<bits/stdc++.h>
using namespace std;
int n,m;
int in[1505];
long long dp[1505];
int head[1505];
struct Node{
    int fro,to,nxt,val;
}edge[50005];
queue<int> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int cnt=1;
    for(int i=1;i<=n;i++) dp[i]=-1e18;
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        in[v]++;
        edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
    }
    dp[1]=0;
    for(int i=1;i<=n;i++){
        if(in[i]==0) q.push(i);
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            in[v]--;
            dp[v]=max(dp[v],dp[u]+w);
            if(in[v]==0) q.push(v);
        }
    }
    if(dp[n]==-1e18) cout<<"-1";
    else cout<<dp[n];
    return 0;
}