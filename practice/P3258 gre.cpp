#include<bits/stdc++.h>
using namespace std;
const int MAXN=3e5+5;
int n;
int num[MAXN];
int head[MAXN];
int tag[MAXN],up[MAXN][30],dep[MAXN];
struct Node{
    int fro,to,nxt;
}edge[2*MAXN];
void dfs(int u,int f){
    dep[u]=dep[f]+1;
    up[u][0]=f;
    for(int i=1;i<=25;i++)
        up[u][i]=up[up[u][i-1]][i-1];
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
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
//tag(差分)是treeu=tree2*u+tree2*u+1传上去的 不是跳链
void sum(int u,int f){
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(v==f) continue;
        sum(v,u);
        tag[u]+=tag[v];
    }
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>num[i];
    int cnt=1;
    for(int i=1;i<=n-1;i++){
        int x,y;
        cin>>x>>y;
        edge[cnt].fro=x,edge[cnt].to=y;
        edge[cnt].nxt=head[x];
        head[x]=cnt;
        cnt++;
        edge[cnt].fro=y,edge[cnt].to=x;
        edge[cnt].nxt=head[y];
        head[y]=cnt;
        cnt++;
    }
    dfs(1,0);
    for(int i=1;i<=n-1;i++){
        int u=num[i];
        int v=num[i+1];
        int l=LCA(u,v);
        tag[u]++,tag[v]++;
        tag[l]--,tag[up[l][0]]--;
    }
    sum(1,0);
    for(int i=2;i<=n;i++) tag[num[i]]--;
    //每个中间的点是上一条路的终点 下一条路的起点
    //2~n-1被算了两次 要-1
    //n餐厅不需要拿 -1
    for(int i=1;i<=n;i++)
        cout<<tag[i]<<'\n';
    return 0;
}