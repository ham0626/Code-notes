#include<bits/stdc++.h>
using namespace std;
int n,m,b;
int cnt=1;
int head[50005],dis[50005];
bool vis[50005];
struct Node{
    int fro,to,nxt,val;
}edge[200005];
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=w;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
priority_queue<pair<int,int>> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m>>b;
    for(int i=1;i<=m;i++){
        int a,b,t;
        cin>>a>>b>>t;
        add(a,b,t);
    }
    memset(dis,0x3f3f3f3f,sizeof(dis));
    dis[1]=0;
    q.push({-dis[1],1});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        vis[u]=false;
        for(int j=head[u];j;j=edge[j].nxt){
            int v=edge[j].to;
            int w=edge[j].val;
            if(dis[v]>dis[u]+w){
                dis[v]=dis[u]+w;
                if(vis[v]==false){
                    vis[v]=true;
                    q.push({-dis[v],v});
                }
            }
        }
    }
    for(int i=1;i<=b;i++){
        int u,v;
        cin>>u>>v;
        cout<<dis[v]+dis[u]<<'\n';
    }
    return 0;
}