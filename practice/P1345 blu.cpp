#include<bits/stdc++.h>
using namespace std;
const int MAXN=16005;
int n,m,s,t;
int cnt=2;
int head[205];
int dep[205],cur[205];
struct Node{
    int fro,to,nxt,val;
}edge[80005];
queue<int> q;
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
int bfs(){
    for(int i=1;i<=2*n;i++) dep[i]=-1;
    dep[s]=0;
    dep[s+n]=0;
    q.push(s);
    q.push(s+n);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(dep[v]==-1&&w>0){
                dep[v]=dep[u]+1;
                q.push(v);
            }
        }
    }
    if(dep[t]==-1) return false;
    else return true;
}
int dfs(int u,int r){
    if(u==t) return r;
    for(int i=cur[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        int w=edge[i].val;
        if(w>0&&dep[v]==dep[u]+1){
            int d=dfs(v,min(w,r));
            if(d>0){
                edge[i].val=w-d;
                edge[i^1].val+=d;
                return d;
            }
        }
        cur[u]=edge[i].nxt;
    }
    return 0;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m>>s>>t;
    for(int i=1;i<=n;i++)
        if(i!=s&&i!=t) 
        add(i,i+n,1);          // 点容量
    for(int i=1;i<=m;i++){
        int u,v; 
        cin>>u>>v;
        add(u+n,v,1e9); 
        add(v+n,u,1e9);         // 原边双向，从出点连入点
    }
    int ans=0;
    while(bfs()){
        int r;
        for(int i=1;i<=2*n;i++) cur[i]=head[i];
        while(r=dfs(s+n,1e9)) ans+=r;
    }
    cout<<ans;
    return 0;
}