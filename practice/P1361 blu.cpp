#include<bits/stdc++.h>
using namespace std;
const int MAXN=4005;
int n,m;
int cnt=2;
int head[MAXN];
int dep[MAXN],cur[MAXN];
struct Node{
    int fro,to,nxt,val;
}edge[4005005];
//s->(ai)->i->(bi)->t
//s->(aj)->j->(bj)->t
//s->(c1)->i+j-INF->i->i+j->(c2)->t
//s->(c1)->i+j-INF->j->i+j->(c2)->t
//s 0
//t 4004
//i+j i+n(A)
//i+j i+m+n(B)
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
    for(int i=1;i<=4004;i++) dep[i]=-1;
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
    if(dep[4004]==-1) return false;
    else return true;
}
int dfs(int u,int r){
    if(u==4004) return r;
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
    cin>>n;
    long long sum=0;
    for(int i=1;i<=n;i++){
        int p;
        cin>>p;
        sum+=p;
        add(0,i,p);
    }
    for(int i=1;i<=n;i++){
        int p;
        cin>>p;
        sum+=p;
        add(i,4004,p);
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        int k,c1,c2;
        cin>>k>>c1>>c2;
        sum+=c1+c2;
        add(0,i+n,c1);
        add(i+m+n,4004,c2);
        for(int j=1;j<=k;j++){
            int l;
            cin>>l;
            add(i+n,l,1e9);
            add(l,i+m+n,1e9);
        }
    }
    long long ans=0;
    while(bfs()){
        int r;
        for(int i=0;i<=4004;i++) cur[i]=head[i];
        while(r=dfs(0,1e9)) ans+=r;
    }
    cout<<sum-ans;
    return 0;
}