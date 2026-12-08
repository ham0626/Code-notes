#include<bits/stdc++.h>
using namespace std;
int n,m;
int cnt=2;
//源点1
//路口1入 1
//路口1出 1+200
//路口2入
//路口2出
//汇点500
int head[550],par[550],lst[100005];
bool inq[550];
long long dis[550],fl[550];
struct Node{
    int fro,to,nxt;
    long long cst,val;
}edge[100005];
queue<int> q;
void add(int u,int v,int w,int c){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w,edge[cnt].cst=c;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=0,edge[cnt].cst=-c;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
}
bool spfa(){
    fill(dis,dis+2*n+1,LLONG_MAX);
    fill(fl,fl+2*n+1,LLONG_MAX);
    dis[1]=0;
    q.push(1);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        inq[u]=false;
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].cst;
            if(dis[v]>dis[u]+w&&edge[i].val>0){//val>0
                par[v]=u;
                lst[v]=i;
                fl[v]=min(fl[u],edge[i].val);
                dis[v]=dis[u]+w;
                if(inq[v]==false){
                    inq[v]=true;
                    q.push(v);
                }
            }
        }
    }
    if(dis[2*n]==LLONG_MAX) return false;
    else return true;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        add(u+n,v,1,w);
    }
    //自己入 自己出
    for(int i=2;i<n;i++) add(i,i+n,1,0);
    //起点终点无花费不限流
    add(1,1+n,1e9,0);
    add(n,2*n,1e9,0);
    long long ans=0;
    long long sum=0;
    while(spfa()){
        ans+=fl[2*n]*dis[2*n];
        sum+=fl[2*n];
        for(int i=2*n;i;i=par[i]){
            edge[lst[i]].val-=fl[2*n];
            edge[lst[i]^1].val+=fl[2*n];
        }
    }
    cout<<sum<<" "<<ans;
    return 0;
}