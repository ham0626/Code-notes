#include<bits/stdc++.h>
using namespace std;
int n,m;
int cnt=2;
int head[405];
long long dis[405],fl[405];
//记录瓶颈
bool inq[405];
int fa[405],lst[60005];
struct Node1{
    int fro,to,nxt;
    long long val,c;
}edge[60005];
queue<int> q;
bool spfa(){
    fill(dis,dis+n+1,LLONG_MAX);
    fill(fl,fl+n+1,LLONG_MAX);
    dis[1]=0;
    q.push(1);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        inq[u]=false;
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].c;
            if(edge[i].val>0&&dis[v]>dis[u]+w){
                fa[v]=u;
                lst[v]=i;
                fl[v]=min(fl[u],edge[i].val);
                //到某个点时流量是多少
                dis[v]=dis[u]+w;
                if(inq[v]==false){
                    inq[v]=true;
                    q.push(v);
                }
            }
        }
    }
    if(dis[n]==LLONG_MAX) return false;
    else return true;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        long long u,v,c,w;
        cin>>u>>v>>c>>w;
        edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=c,edge[cnt].c=w;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
        edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=0,edge[cnt].c=-w;
        edge[cnt].nxt=head[v];
        head[v]=cnt;
        cnt++;
    }
    long long ans=0;
    long long flow=0;
    while(spfa()){
        ans+=fl[n]*dis[n];
        flow+=fl[n];
        //记录这一次的和
        for(int i=n;i;i=fa[i]){
            edge[lst[i]].val-=fl[n];
            edge[lst[i]^1].val+=fl[n];
        }
    }
    cout<<flow<<" ";
    cout<<ans;//最小费用
    return 0;
}