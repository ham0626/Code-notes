#include<bits/stdc++.h>
using namespace std;
int m,n;
int cnt=2;
//假设全取 相邻两格得放弃一个
//行+列=奇数/偶数染色
//源点0
//奇格
//奇到相邻偶格子=INF
//偶格
//汇点 15000
int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
int dep[15005],head[15005],cur[15005];
int mapp[105][105];
queue<int> q;
struct Node{
    int fro,to,nxt;
    long long val;
}edge[100005];
void add(int u,int v,long long w){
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
bool bfs(){
    for(int i=0;i<=15000;i++) dep[i]=-1;
    dep[0]=0;
    q.push(0);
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
    if(dep[15000]==-1) return false;
    else return true;
}
long long dfs(int u,long long r){
    if(u==15000) return r;
    for(int i=cur[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        long long w=edge[i].val;
        if(dep[v]==dep[u]+1&&w>0){
            long long d=dfs(v,min(w,r));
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
    cin>>m>>n;
    long long sum=0;
    for(int i=1;i<=m;i++)
        for(int j=1;j<=n;j++)
        cin>>mapp[i][j],sum+=mapp[i][j];
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            if((i+j)%2!=0){//奇格
                add(0,i*(n+1)+j,mapp[i][j]);
                for(int k=0;k<=3;k++){
                    int nx=i+dx[k];
                    int ny=j+dy[k];
                    if(nx<1||nx>m||ny<1||ny>n) continue;
                    add(i*(n+1)+j,nx*(n+1)+ny,LLONG_MAX);
                }
            }
            else{
                add(i*(n+1)+j,15000,mapp[i][j]);
            }
        }
    }
    long long ans=0;
    while(bfs()){
        int r;
        for(int i=0;i<=15000;i++) cur[i]=head[i];
        while(r=dfs(0,LLONG_MAX)) ans+=r;
    }
    cout<<sum-ans;
    return 0;
}