#include<bits/stdc++.h>
using namespace std;
const int MAXN=5005;
int n,m,k;
int head[MAXN],siz[MAXN];
int dis[MAXN][2];
struct Node{
    int fro,to,nxt,val;
}edge[200005];
bool che[MAXN][MAXN];
priority_queue<pair<int,int>> q1;
priority_queue<pair<int,int>> q2;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(dis,0x3f3f3f3f,sizeof(dis));
    cin>>n>>m>>k;
    int cnt=1;
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        if(u==v) continue;
        if(che[u][v]==false){
            che[u][v]=true;
            siz[u]++;
        }
        if(che[v][u]==false){
            che[v][u]=true;
            siz[v]++;
        }
        edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
        edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=w;
        edge[cnt].nxt=head[v];
        head[v]=cnt;
        cnt++;
    }
    dis[1][0]=0;
    q1.push({-dis[1][0],1});
    while(!q1.empty()){
        int cur=q1.top().second;
        q1.pop();
        for(int i=head[cur];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(siz[v]<k&&v!=n&&v!=1) continue;
            if(dis[v][0]>dis[cur][0]+w){//最短路
                dis[v][1]=min(dis[v][1],dis[v][0]);
                dis[v][0]=dis[cur][0]+w;
                q1.push({-dis[v][0],v});
                q2.push({-dis[v][1],v});
            }
            if(dis[v][0]<dis[cur][0]+w&&dis[v][1]>dis[cur][0]+w){
                dis[v][1]=dis[cur][0]+w;
                q2.push({-dis[v][1],v});
            }
        }
    }
    while(!q2.empty()){
        int cur=q2.top().second;
        int d=-q2.top().first;
        q2.pop();
        if(d!=dis[cur][1]) continue;
        for(int i=head[cur];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(siz[v]<k&&v!=n&&v!=1) continue;
            if(dis[v][1]>dis[cur][1]+w){//可以更新
                dis[v][1]=dis[cur][1]+w;
                q2.push({-dis[v][1],v});
            } 
        }
    }
    if(dis[n][1]!=0x3f3f3f3f) cout<<dis[n][1];
    else cout<<"-1";
    return 0;
}