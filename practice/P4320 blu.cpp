//圆方树
#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e6+5;
int n,m,q;
int timer,top,gro;
struct Node{
    int fro,to,nxt;
}edge[2*MAXN];
struct Node2{
    int fro,to,nxt;
}edge2[2*MAXN];
int head[MAXN],head2[MAXN];
int dfn[MAXN],low[MAXN],stk[2*MAXN];
int dep[MAXN],up[MAXN][28];
int mark[MAXN];
vector<int> son[2*MAXN];
//把环缩掉 确保图变成树 树两个点之间的路径就是交际
//圆点:原图的点
//方点：点双
void tarjan(int u,int f){//父边
    dfn[u]=low[u]=++timer;
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(i==(f^1)) continue;
        if(dfn[v]==0){
            stk[++top]=i;
            tarjan(v,i);
            low[u]=min(low[u],low[v]);
            if(low[v]>=dfn[u]){
                gro++;
                while(true){
                    int x=stk[top--];
                    int uu=edge[x].fro;
                    int vv=edge[x].to;
                    if(mark[uu]!=gro){
                        mark[uu]=gro;
                        son[gro].push_back(uu);
                    }
                    if(mark[vv]!=gro){
                        mark[vv]=gro;
                        son[gro].push_back(vv);
                    }
                    if(x==i) break;
                }
            }
        }
        else{
            if(dfn[v]<dfn[u]){
                stk[++top]=i;
                low[u]=min(low[u],dfn[v]);
            }
        }
    }
    return;
}
void dfs(int u,int f){
    dep[u]=dep[f]+1;
    up[u][0]=f;
    for(int i=1;i<=25;i++)
        up[u][i]=up[up[u][i-1]][i-1];
    for(int i=head2[u];i;i=edge2[i].nxt){
        int v=edge2[i].to;
        if(v==f) continue;
        dfs(v,u);
    }
    return;
}
int LCA(int a,int b){
    if(dep[a]<dep[b]) swap(a,b);
    for(int i=25;i>=0;i--){
        int v=up[a][i];
        if(dep[v]>=dep[b])
        a=v;
    }
    if(a==b) return a;
    for(int i=25;i>=0;i--){
        if(up[a][i]!=up[b][i])
        a=up[a][i],b=up[b][i];
    }
    return up[a][0];
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int cnt=2;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        edge[cnt].fro=u,edge[cnt].to=v;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
        edge[cnt].fro=v,edge[cnt].to=u;
        edge[cnt].nxt=head[v];
        head[v]=cnt;
        cnt++;
    }
    for(int i=1;i<=n;i++){
        if(dfn[i]==0) tarjan(i,0);
    }
    cin>>q;
    int num=1;
    for(int i=1;i<=gro;i++){
        for(int j=0;j<son[i].size();j++){
            int u=son[i][j];
            edge2[num].fro=u,edge2[num].to=n+i;
            edge2[num].nxt=head2[u];
            head2[u]=num;
            num++;
            edge2[num].fro=n+i,edge2[num].to=u;
            edge2[num].nxt=head2[n+i];
            head2[n+i]=num;
            num++;
        }
    }
    dfs(1,0);
    for(int i=1;i<=q;i++){
        int u,v;
        cin>>u>>v;
        int l=LCA(u,v);
        cout<<(dep[u]+dep[v]-2*dep[l])/2+1<<'\n';
    }
    return 0;
}