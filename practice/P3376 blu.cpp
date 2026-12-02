#include<bits/stdc++.h>
using namespace std;
//最大流 在边容量和流量守恒两个约束下 源到汇能送的总流量最大
//容量最大=所有路径和
//中间点流入=流出
//正边=还允许多少流过 反边=已经流过多少(正+反=val)
long long n,m,s,t;
int head[205],dep[205],cur[205];
queue<int> q;
struct Node{
    int fro,to,nxt;
    long long val;
}edge[10005];
bool bfs(){
    for(int i=1;i<=204;i++) dep[i]=-1;
    dep[s]=0;
    q.push(s);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            long long w=edge[i].val;
            if(w>0&&dep[v]==-1){
                dep[v]=dep[u]+1;
                q.push(v);
            }
        }
    }
    if(dep[t]==-1) return false;//走不到终点
    else return true;
}
long long dfs(long long u,long long r){//序号 剩余流量
    if(u==t) return r;
    for(int i=cur[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        long long w=edge[i].val;
        if(dep[v]==dep[u]+1&&w>0){//还能往下流
            long long d=dfs(v,min(w,r));
            if(d>0){
                edge[i].val=w-d;
                edge[i^1].val+=d;
                return d;//这条边实际流量
            }
            cur[u]=edge[i].nxt;
        }
    }
    return 0;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m>>s>>t;
    int cnt=2;
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
        edge[cnt].fro=v,edge[cnt].to=u;
        edge[cnt].nxt=head[v];
        head[v]=cnt;
        cnt++;
    }
    long long ans=0;
    while(bfs()){
        long long r;
        for(int i=1;i<=n;i++) cur[i]=head[i];
        while(r=dfs(s,1e18)) ans+=r;
    }
    cout<<ans;
    return 0;
}