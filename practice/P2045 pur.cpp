#include<bits/stdc++.h>
using namespace std;
int n,k;
int cnt=2;
//源点0
//val=k cst=0
//起点入
//起点出
//cst是路径和
//路径
//终点入
//终点出
//val=k cst=0
//汇点5500
//id:i*(n+1)+j
//入:2*id-1
//出:2*id
int num[55][55];
int head[5505];
int dis[5505],fl[5505],fa[5505];
int dx[2]={1,0},dy[2]={0,1};
bool inq[5505];
int lst[500005];
queue<int> q;
struct Node{
    int fro,to,nxt;
    int val,cst;
}edge[500005];
void add(int u,int v,int w,int c){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w,edge[cnt].cst=c;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].cst=-c;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
bool spfa(){
    fl[0]=k;
    for(int i=1;i<=5504;i++) dis[i]=0x3f3f3f3f;
    dis[0]=0;
    q.push(0);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        inq[u]=false;
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(dis[v]>dis[u]+edge[i].cst&&w>0){
                fa[v]=u;
                lst[v]=i;
                fl[v]=min(fl[u],w);
                dis[v]=dis[u]+edge[i].cst;
                if(inq[v]==false){//*
                    inq[v]=true;
                    q.push(v);
                }
            }
        }
    }
    if(dis[5500]==0x3f3f3f3f) return false;
    else return true;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>k;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
        cin>>num[i][j];
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            for(int p=0;p<=1;p++){
                int nx=i+dx[p];
                int ny=j+dy[p];
                if(nx>n||ny>n) continue;
                add((i*(n+1)+j)*2,2*(nx*(n+1)+ny)-1,k,0);
            }
        }
    }
    //源点->起点
    add(0,2*n+3,k,0);
    //终点->汇点
    add(2*(n*n+2*n),5500,k,0);
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++){//自己入连自己出
            add(2*(i*(n+1)+j)-1,2*(i*(n+1)+j),k-1,0);
            add(2*(i*(n+1)+j)-1,2*(i*(n+1)+j),1,-num[i][j]);
    }
    long long ans=0;
    while(spfa()){
        ans+=fl[5500]*dis[5500];
        for(int i=5500;i;i=fa[i]){//*
            edge[lst[i]].val-=fl[5500];
            edge[lst[i]^1].val+=fl[5500];
        }
    }
    cout<<-ans;
    return 0;
}