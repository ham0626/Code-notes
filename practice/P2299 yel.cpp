#include<bits/stdc++.h>
using namespace std;
int n,m;
int cnt=1;
long long dis[2505];
int head[2505];
struct Node{
    int fro,to,nxt;
    long long val;
}edge[400005];
priority_queue<pair<long long,int>> q;
void add(int u,int v,long long w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    fill(dis+1,dis+n+1,LLONG_MAX);
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        add(u,v,w);
        add(v,u,w);
    }
    dis[1]=0;
    q.push({-dis[1],1});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            long long w=edge[i].val;
            if(dis[v]>dis[u]+w){
                dis[v]=dis[u]+w;
                q.push({-dis[v],v});
            }
        }
    }
    cout<<dis[n];
    return 0;
}