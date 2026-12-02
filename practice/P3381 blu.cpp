#include<bits/stdc++.h>
using namespace std;
const int MAXN=5e3+5;
//源点 0
//货物量
//仓库 1~100
//运输费用
//商店 101~200
//需求量
//汇点300
int n,m,s,t;
int flow;
int cnt=2;
int head[MAXN],dis[MAXN];
int pre[MAXN],lst[MAXN],fl[MAXN];
//前一个点的坐标 前一个边的序号 当前最短路的最小限流
bool inq[MAXN];
struct Node{
    int fro,to,nxt,val,cost;
}edge[100005];
queue<int> q;
void add(int u,int v,int w,int c){//限流 单位费用
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w,edge[cnt].cost=c;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].cost=-c;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
bool spfa(){
    memset(dis,0x3f3f3f3f,sizeof(dis));
    memset(fl,0x3f3f3f3f,sizeof(fl));//最小流量
    queue<int> q;
    dis[s]=0;
    q.push(s);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        inq[u]=false;
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].cost;
            if(edge[i].val>0&&dis[v]>dis[u]+w){
                lst[v]=i;
                pre[v]=u;
                fl[v]=min(fl[u],edge[i].val);
                dis[v]=dis[u]+w;
                if(inq[v]==false){
                inq[v]=true;
                q.push(v);
                }
            }
        }
    }
    if(dis[t]!=0x3f3f3f3f) return true;
    else return false;
}
int spd(){//返回边的取值
    int cst=0;
    while(spfa()){
        int r=fl[t];
        cst+=r*dis[t];
        flow+=r;
        for(int i=t;i;i=pre[i]){
            edge[lst[i]].val-=r;
            edge[lst[i]^1].val+=r;
        }
    }
    return cst;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m>>s>>t;
    cnt=2;
    for(int i=1;i<=m;i++){
        int u,v,w,c;
        cin>>u>>v>>w>>c;
        add(u,v,w,c);
    }
    int r=spd();
    cout<<flow<<" "<<r<<'\n';
    return 0;
}