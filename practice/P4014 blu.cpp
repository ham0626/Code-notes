#include<bits/stdc++.h>
using namespace std;
int n;
int cnt=2;
int head[155],dis[155],fl[155];
//记录瓶颈
bool inq[155];
int fa[155],lst[10005];
int cst[155][155];
//源点0
//n个工人 1~50
//效益cij
//n个工作 51~100
//汇点 150
struct Node1{
    int fro,to,nxt,val,c;
}edge[10005];
queue<int> q;
void add(int u,int v,int w,int c){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w,edge[cnt].c=c;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=0,edge[cnt].c=-c;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
void build(int op){
    cnt=2;
    memset(head,0,sizeof(head));
    //源点->工人
    for(int i=1;i<=n;i++) add(0,i,1,0);
    //工作->汇点
    for(int i=1;i<=n;i++) add(i+50,150,1,0);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            add(i,j+50,1,op*cst[i][j]);
        }
    }
    return;
}
bool spfa(){
    memset(dis,0x3f3f3f3f,sizeof(dis));
    memset(fl,0x3f3f3f3f,sizeof(fl));//*
    dis[0]=0;
    q.push(0);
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
    if(dis[150]==0x3f3f3f3f) return false;
    else return true;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
        cin>>cst[i][j];
    build(1);
    int ans=0;
    while(spfa()){
        ans+=fl[150]*dis[150];
        //记录这一次的和
        for(int i=150;i;i=fa[i]){
            edge[lst[i]].val-=fl[150];
            edge[lst[i]^1].val+=fl[150];
        }
    }
    cout<<ans<<'\n';
    build(-1);
    ans=0;
    while(spfa()){
        ans+=fl[150]*dis[150];
        //记录这一次的和
        for(int i=150;i;i=fa[i]){
            edge[lst[i]].val-=fl[150];
            edge[lst[i]^1].val+=fl[150];
        }
    }
    cout<<-ans;
    return 0;
}