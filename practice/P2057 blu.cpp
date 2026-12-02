#include<bits/stdc++.h>
using namespace std;
int n,m;
int op[305],cur[305],dep[305],head[305];
//源点:s(同意)0
//所有同意的小朋友(和源点w=1 只能走一次)
//朋友关系
//所有不同意的小朋友
//汇点:t(反对) 301
queue<int> q;
struct Node{
    int fro,to,nxt,val;
}edge[200005];
bool bfs(){
    for(int i=0;i<=304;i++) dep[i]=-1;
    dep[0]=0;
    q.push(0);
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
    if(dep[301]==-1) return false;
    else return true;
}
int dfs(int u,int r){
    if(u==301) return r;
    for(int i=cur[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        int w=edge[i].val;
        if(dep[v]==dep[u]+1&&w>0){
            int d=dfs(v,min(r,w));
            if(d>0){
                edge[i].val=w-d;
                edge[i^1].val+=d;
                return d;
            }
        }
        cur[u]=edge[i].nxt;//dfs
    }
    return 0;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>op[i];
    int cnt=2;
    for(int i=1;i<=n;i++){
        if(op[i]==1){
            edge[cnt].fro=0,edge[cnt].to=i,edge[cnt].val=1;
            edge[cnt].nxt=head[0];
            head[0]=cnt;
            cnt++;
            edge[cnt].fro=i,edge[cnt].to=0;
            edge[cnt].nxt=head[i];
            head[i]=cnt;
            cnt++;
        }
        else{
            edge[cnt].fro=i,edge[cnt].to=301,edge[cnt].val=1;
            edge[cnt].nxt=head[i];
            head[i]=cnt;
            cnt++;
            edge[cnt].fro=301,edge[cnt].to=i;
            edge[cnt].nxt=head[301];
            head[301]=cnt;
            cnt++;
        }
    }
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=1;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
        edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=1;
        edge[cnt].nxt=head[v];
        head[v]=cnt;
        cnt++;
    }
    int ans=0;
    while(bfs()){
        int r;
        for(int i=0;i<=304;i++) cur[i]=head[i];
        while(r=dfs(0,1e9)) ans+=r;
    }
    cout<<ans;
    return 0;
}