#include<bits/stdc++.h>
using namespace std;
//源点 0
//货物量
//仓库 1~100
//运输费用
//商店 101~200
//需求量
//汇点300
int m,n;
int cnt=2;
int head[305],dis[305];
int pre[305],lst[305],fl[305];
//前一个点的坐标 前一个边的序号 当前最短路的最小限流
int sto[305],nes[305];
int c[305][305];
bool inq[305];
struct Node{
    int fro,to,nxt,val,cost;
}edge[400005];
queue<int> q;
void add(int u,int v,int w,int c){//限流 单位费用
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w,edge[cnt].cost=c;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].cost=-c,edge[cnt].val=0;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
void build(int op){
    memset(head,0,sizeof(head));
    cnt=2;
    for(int i=1;i<=m;i++){//源点到商店
        cin>>sto[i];
        add(0,i,sto[i],0);
    }
    for(int i=1;i<=n;i++){//仓库到汇点
        cin>>nes[i];
        add(100+i,300,nes[i],0);
    }
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            cin>>c[i][j];
            add(i,j+100,0x3f3f3f3f,op*c[i][j]);
        }
    }
}
bool spfa(){
    memset(dis,0x3f3f3f3f,sizeof(dis));
    memset(fl,0x3f3f3f3f,sizeof(fl));//最小流量
    queue<int> q;
    dis[0]=0;
    q.push(0);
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
    if(dis[300]!=0x3f3f3f3f) return true;
    else return false;
}
int spd(){//返回边的取值
    int cst=0;
    while(spfa()){
        int r=fl[300];
        cst+=r*dis[300];
        for(int i=300;i;i=pre[i]){
            edge[lst[i]].val-=r;
            edge[lst[i]^1].val+=r;
        }
    }
    return cst;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>m>>n;
    memset(head,0,sizeof(head));
    cnt=2;
    for(int i=1;i<=m;i++){//源点到商店
        cin>>sto[i];
        add(0,i,sto[i],0);
    }
    for(int i=1;i<=n;i++){//仓库到汇点
        cin>>nes[i];
        add(100+i,300,nes[i],0);
    }
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            cin>>c[i][j];
            add(i,j+100,0x3f3f3f3f,c[i][j]);
        }
    }
    cout<<spd()<<'\n';
    build(-1);//最大值
    cout<<-spd();
    return 0;
}