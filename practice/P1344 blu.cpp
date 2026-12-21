#include<bits/stdc++.h>
using namespace std;
const int MAXN=35;
int n,m;
int cnt=2;
int dep[MAXN],cur[MAXN],head[MAXN];
bool inq[MAXN];
queue<int> q;
struct Node{
    int fro,to,nxt;
    long long val;
}edge[4005];
void add(int u,int v,long long w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w*(m+1)+1;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
bool bfs(){
    for(int i=1;i<=34;i++) dep[i]=-1;
    dep[1]=1;
    q.push(1);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        inq[u]=false;
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            long long w=edge[i].val;
            if(w>0&&dep[v]==-1){
                dep[v]=dep[u]+1;
                if(inq[v]==false){
                    inq[v]=true;
                    q.push(v);
                }
            }
        }
    }
    if(dep[n]==-1) return false;
    else return true;
}
long long dfs(int u,long long r){
    if(u==n) return r;
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        long long w=edge[i].val;
        if(w>0&&dep[v]==dep[u]+1){
            long long d=dfs(v,min(w,r));
            if(d>0){
                edge[i].val=w-d;
                edge[i^1].val+=d;
                return d;
            }
        }
    }
    return 0;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        add(u,v,w);
    }
    long long ans=0;
    while(bfs()){
        long long r;
        for(int i=1;i<=34;i++) cur[i]=head[i];
        while(r=dfs(1,LLONG_MAX)) ans+=r;
    }
    cout<<ans/(m+1)<<" "<<ans%(m+1);
    return 0;
}