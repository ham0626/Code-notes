#include<bits/stdc++.h>
using namespace std;
int n,m;
int cnt=1;
int head[50005],dis[50005];
bool vis[50005];
struct Node{
    int fro,to,nxt;
}edge[100005];
void add(int u,int v){
    edge[cnt].fro=u,edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
priority_queue<pair<int,int>> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(dis,0x3f3f3f3f,sizeof(dis));
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        add(u,v);
    }
    dis[1]=0;
    q.push({-dis[1],1});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        vis[u]=true;
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            if(dis[v]>dis[u]+1){
                dis[v]=dis[u]+1;
                if(vis[v]==false)
                    q.push({-dis[v],v});
            }
        }
    }
    int maxx=0,id=0;
    for(int i=2;i<=n;i++){
        if(dis[i]!=0x3f3f3f3f){
            if(dis[i]>maxx) maxx=dis[i],id=i;
        }
    }
    int ans=0;
    for(int i=2;i<=n;i++){
        if(dis[i]==maxx) ans++;
    }
    cout<<id<<" "<<maxx<<" "<<ans;
    return 0;
}