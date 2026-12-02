#include<bits/stdc++.h>
using namespace std;
const int MAXN=100005;
//边差分：diff[u]++, diff[v]++, diff[lca] -= 2
int n,m;
int head[MAXN],fa[MAXN],dep[MAXN],up[MAXN][31];
int diff[MAXN];
struct Node{
    int fro,to,nxt;
}edge[2*MAXN];
void dfs(int u,int f){
    dep[u]=dep[f]+1;
    up[u][0]=f;
    for(int i=1;i<=30;i++)
        up[u][i]=up[up[u][i-1]][i-1];
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(v==f) continue;
        dfs(v,u);
    }
    return;
}
int find(int x){
    if(fa[x]==x) return x;
    else return fa[x]=find(fa[x]);
}
int LCA(int a,int b){
    if(dep[a]<dep[b]) swap(a,b);
    for(int i=30;i>=0;i--){
        int v=up[a][i];
        if(dep[v]>=dep[b])
        a=v;
    }
    if(a==b) return a;
    for(int i=30;i>=0;i--){
        if(up[a][i]!=up[b][i])
        a=up[a][i],b=up[b][i];
    }
    return up[a][0];
}
void add(int u,int f){
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(v==f) continue;
        add(v,u);
        diff[u]+=diff[v];
    }
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int cnt=1;
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=n-1;i++){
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
    dfs(1,0);
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        int l=LCA(u,v);
        diff[u]++;
        diff[v]++;
        diff[l]-=2;
    }
    add(1,0);
    //主要边=0 肯定断开 附加边随便减
    //主要边=1 只能切这里
    //主要边=2 切不掉
    int ans0=0,ans1=0;
    for(int i=2;i<=n;i++){
        if(diff[i]==0) ans0++;
        else if(diff[i]==1) ans1++;
    }
    cout<<ans0*m+ans1;
    return 0;
}