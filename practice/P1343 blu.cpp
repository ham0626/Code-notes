#include<bits/stdc++.h>
using namespace std;
int n,m,x;
int cnt=2;
int head[205],dep[205],cur[205];
struct Node{
    int fro,to,nxt;
    long long val;
}edge[4005];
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
bool bfs(){
    for(int i=1;i<=200;i++) dep[i]=-1;
    dep[1]=0;
    q.push(1);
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
    if(dep[n]==-1) return false;
    else return true;
}
long long dfs(int u,long long r){
    if(u==n) return r;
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
    cin>>n>>m>>x;
    for(int i=1;i<=m;i++){
        int a,b,c;
        cin>>a>>b>>c;
        add(a,b,c);
    }
    long long sum=0;
    while(bfs()){
        long long r;
        for(int i=1;i<=200;i++) cur[i]=head[i];
        while(r=dfs(1,1e9)) sum+=r;
    }
    if(sum==0){
        cout<<"Orz Ni Jinan Saint Cow!";
        return 0;
    }
    cout<<sum<<" "<<(x+sum-1)/sum;
    return 0;
}