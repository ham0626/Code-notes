#include<bits/stdc++.h>
using namespace std;
int n,m,k;
int cnt=2,lin=2;
int head[1005],fl[1005],par[1005],dis[1005];
int head2[1005],fl2[1005],par2[1005],dis2[1005];
bool inq[1005];
int lst[1000005],lst2[1000005];
queue<int> q;
struct Node{
    int fro,to,nxt,val,cst;
}edge[1000005];
struct Node2{
    int fro,to,nxt,val,cst;
}edge2[1000005];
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
void add2(int u,int v,int w,int c){
    edge2[lin].fro=u,edge2[lin].to=v,edge2[lin].val=w,edge2[lin].cst=c;
    edge2[lin].nxt=head2[u];
    head2[u]=lin;
    lin++;
    edge2[lin].fro=v,edge2[lin].to=u,edge2[lin].cst=-c;
    edge2[lin].nxt=head2[v];
    head2[v]=lin;
    lin++;
    return;
}
bool spfa(){
    memset(dis,0x3f3f3f3f,sizeof(dis));
    dis[1]=0;
    fl[1]=0x3f3f3f3f;
    q.push(1);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        inq[u]=false;
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].cst;
            if(dis[v]>dis[u]+w&&edge[i].val>0){
                dis[v]=dis[u]+w;
                par[v]=u;
                lst[v]=i;
                fl[v]=min(fl[u],edge[i].val);
                if(inq[v]==false){
                    inq[v]=true;
                    q.push(v);
                }
            }
        }
    }
    if(dis[n]==0x3f3f3f3f) return false;
    else return true;
}
bool spfa2(){
    memset(dis2,0x3f3f3f3f,sizeof(dis2));
    dis2[0]=0;
    fl2[0]=0x3f3f3f3f;
    q.push(0);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        inq[u]=false;
        for(int i=head2[u];i;i=edge2[i].nxt){
            int v=edge2[i].to;
            int w=edge2[i].cst;
            if(dis2[v]>dis2[u]+w&&edge2[i].val>0){
                dis2[v]=dis2[u]+w;
                par2[v]=u;
                lst2[v]=i;
                fl2[v]=min(fl2[u],edge2[i].val);
                if(inq[v]==false){
                    inq[v]=true;
                    q.push(v);
                }
            }
        }
    }
    if(dis2[n]==0x3f3f3f3f) return false;
    else return true;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m>>k;
    for(int i=1;i<=m;i++){
        int u,v,c,w;
        cin>>u>>v>>c>>w;
        add(u,v,c,w);
        add2(u,v,c,0);
        add2(u,v,0x3f3f3f3f,w);
    }
    int sum=0;
    while(spfa()){
        sum+=fl[n];
        for(int i=n;i;i=par[i]){
            edge[lst[i]].val-=fl[n];
            edge[lst[i]^1].val+=fl[n];
        }
    }
    cout<<sum<<" ";
    add2(0,1,sum+k,0);
    int ans=0;
    while(spfa2()){
        ans+=fl2[n]*dis2[n];
        for(int i=n;i;i=par2[i]){
            edge2[lst2[i]].val-=fl2[n];
            edge2[lst2[i]^1].val+=fl2[n];
        }
    }
    cout<<ans;
    return 0;
}