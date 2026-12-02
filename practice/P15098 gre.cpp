#include<bits/stdc++.h>
using namespace std;
const int MAXN=3e5+5;
int n,m;
int cnt=1;
int sum=MAXN,lin=1;
int fa[2*MAXN],head[2*MAXN],val[2*MAXN],sz[2*MAXN];
long long ans[2*MAXN],num[2*MAXN];
struct Node{
    int fro,to,nxt,val;
}edge[2*MAXN];
struct reNode{
    int fro,to,nxt;
    long long val;
}reedge[2*MAXN];
bool comp(Node x,Node y){
    return x.val<y.val;
}
int find(int x){
    if(x==fa[x]) return x;
    else return fa[x]=find(fa[x]);
}
void dfs(int u,long long acc){
    if(u<=n){
        ans[u]=num[u]+acc;
        sz[u]=1;
        return;
    }
    int a=0,b=0;
    for(int i=head[u];i;i=reedge[i].nxt){
        if(a==0) a=reedge[i].to;
        else b=reedge[i].to;
        //两个儿子
    }
    dfs(a,acc+(long long)val[u]*sz[b]);
    dfs(b,acc+(long long)val[u]*sz[a]);
    return;
}
void recon(){
    for(int i=1;i<cnt;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        int ru=find(u),rv=find(v);
        if(rv!=ru){
            fa[ru]=fa[rv]=fa[sum]=sum;
            sz[sum]=sz[ru]+sz[rv];
            val[sum]=edge[i].val;
            reedge[lin].fro=sum,reedge[lin].to=ru;
            reedge[lin].nxt=head[sum];
            head[sum]=lin;
            lin++;
            reedge[lin].fro=sum,reedge[lin].to=rv;
            reedge[lin].nxt=head[sum];
            head[sum]=lin;
            lin++;
            sum++;
        }
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=2*MAXN-1;i++) fa[i]=i;
    for(int i=1;i<=n;i++) cin>>num[i],sz[i]=1;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=max(num[u],num[v]);
        cnt++;
    }
    sort(edge+1,edge+cnt,comp);
    recon();
    dfs(sum-1,0);
    for(int i=1;i<=n;i++) cout<<ans[i]<<" ";
    return 0;
}