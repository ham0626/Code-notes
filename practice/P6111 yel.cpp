#include<bits/stdc++.h>
using namespace std;
int n,q;
int num;
int cnt=1,lin=1;
int fa[10005],head[10005],dep[10005],up[10005][25];
int val[10005],siz[10005];
struct Node{
    int fro,to,val,nxt;
}edge[10005];
struct reNode{
    int fro,to,nxt;
}reedge[10005];
int find(int x){
    if(fa[x]==x) return x;
    else return fa[x]=find(fa[x]);
}
bool comp(Node x,Node y){
    return x.val>y.val;
}
void dfs(int u,int f){
    dep[u]=dep[f]+1;
    up[u][0]=f;
    for(int i=1;i<24;i++)
        up[u][i]=up[up[u][i-1]][i-1];
    for(int i=head[u];i;i=reedge[i].nxt){
        int v=reedge[i].to;
        if(v==f) continue;
        dfs(v,u);
        siz[u]+=siz[v];
    }
    return;
}
void recon(){
    for(int i=1;i<cnt;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        int ru=find(u);
        int rv=find(v);
        if(ru!=rv){
            fa[ru]=fa[rv]=fa[num]=num;
            val[num]=edge[i].val;//当前限制的边权
            reedge[lin].fro=num,reedge[lin].to=ru;
            reedge[lin].nxt=head[num];
            head[num]=lin;
            lin++;
            reedge[lin].fro=num,reedge[lin].to=rv;
            reedge[lin].nxt=head[num];
            head[num]=lin;
            lin++;
            num++;
        }
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>q;
    for(int i=1;i<=n;i++) siz[i]=1;
    for(int i=1;i<=10004;i++) fa[i]=i;
    for(int i=1;i<=n-1;i++){
        int u,v,w;
        cin>>u>>v>>w;
        edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
        cnt++;
    }
    sort(edge+1,edge+cnt,comp);
    num=n+1;
    recon();
    dfs(num-1,0);
    while(q--){
        int k,v;
        cin>>k>>v;
        for(int i=24;i>=0;i--){
            int t=up[v][i];
            if(val[t]>=k&&t!=0)
            v=t;
        }
        cout<<siz[v]-1<<'\n';
    }
    return 0;
}