#include<bits/stdc++.h>
using namespace std;
const long long INF=1LL<<60;
int n,m;
int cur[205],dep[205],head[205];
//源点0
//边权为赞助费
//实验1~50
//极大值
//仪器51~100
//边权为花费
//汇点150
queue<int> q;
int cnt=2;
long long sum;
struct Node{
    int fro,to,nxt;
    long long val;
}edge[200005];
void add(int u,int v,long long w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
}
bool bfs(){
    for(int i=0;i<=150;i++) dep[i]=-1;
    dep[0]=0;
    q.push(0);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            long long w=edge[i].val;
            if(dep[v]==-1&&w>0){
                dep[v]=dep[u]+1;
                q.push(v);
            }
        }
    }
    if(dep[150]==-1) return false;
    else return true;
}
long long dfs(int u,long long r){
    if(u==150) return r;
    for(int i=cur[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        long long w=edge[i].val;
        if(dep[v]==dep[u]+1&&w>0){
            long long d=dfs(v,min(r,w));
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
    cin>>m>>n;
    for(int i=1;i<=m;i++){
        long long w;
        cin>>w;
        sum+=w;
        add(0,i,w);//源点到实验
        string line; getline(cin,line);
        stringstream ss(line);
        int tool;
        while(ss>>tool) add(i,m+tool,INF);
    }
    for(int i=1;i<=n;i++){
        long long w;
        cin>>w;
        add(m+i,150,w);
    }
    long long ans=0;
    while(bfs()){
        long long r;
        for(int i=0;i<=150;i++) cur[i]=head[i];
        while(r=dfs(0,INF)) ans+=r;
    }
    for(int i=1;i<=m;i++)   
        if(dep[i]!=-1)  
        cout<<i<<' ';
    cout<<'\n';
    for(int i=1;i<=n;i++)   
        if(dep[m+i]!=-1) cout<<i<<' ';
    cout<<'\n'<<sum-ans;
    return 0;
    }