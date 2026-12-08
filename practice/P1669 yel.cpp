#include<bits/stdc++.h>
using namespace std;
int n,m,sum;
int head[1005];
bool vis[1005];
priority_queue<pair<int,int>> q;
struct Node{
    int fro,to,nxt,val;
}edge[40005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int cnt=1;
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
        edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=w;
        edge[cnt].nxt=head[v];
        head[v]=cnt;
        cnt++;
    }
    q.push({0,1});
    long long ans=0;
    while(!q.empty()){
        int d=q.top().first;//当前最短长度
        int u=q.top().second;//要去的点
        q.pop();
        if(vis[u]==true) continue;
        vis[u]=true;
        ans+=d;
        sum++;
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            if(vis[v]==true) continue;
            q.push({edge[i].val,v});
        }
    }
    
    if(sum==n) cout<<ans;
    else cout<<"-1";
    return 0;
}