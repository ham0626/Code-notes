#include<bits/stdc++.h>
using namespace std;
//半连通：图里任意两个点 要么u能走到v，要么v能走到u
//至少一个方向通
const int MAXN=1e5+5;
int n,m,x;
int timer,top,gro;
int head[MAXN],dp[MAXN],sum[MAXN],in[MAXN];//点数 方案数
int dfn[MAXN],low[MAXN],belong[MAXN],stk[MAXN],val[MAXN];
bool instk[MAXN];
vector<int> pa[MAXN];
queue<int> q;
struct Node{
    int fro,to,nxt;
}edge[10*MAXN];
void tarjan(int u){
    dfn[u]=low[u]=++timer;
    instk[u]=true;
    stk[++top]=u;
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(dfn[v]==0){
            tarjan(v);
            low[u]=min(low[u],low[v]);
        }
        else if(instk[v]==true)
            low[u]=min(low[u],dfn[v]);
        else continue;
    }
    if(dfn[u]==low[u]){
        gro++;
        while(true){
            int x=stk[top--];
            instk[x]=false;
            belong[x]=gro;
            val[gro]++;
            if(x==u) break;
        }
    }
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m>>x;
    int cnt=1;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        edge[cnt].fro=u,edge[cnt].to=v;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
    }
    for(int i=1;i<=n;i++){
        if(dfn[i]==0) tarjan(i);
    }
    for(int i=1;i<=gro;i++) dp[i]=val[i],sum[i]=1;
    for(int i=1;i<cnt;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        if(belong[u]!=belong[v]){
            u=belong[u],v=belong[v];
            pa[u].push_back(v);
        }
    }
    for(int i=1;i<=gro;i++){//排序去重
        sort(pa[i].begin(),pa[i].end());
        pa[i].erase(unique(pa[i].begin(),pa[i].end()),pa[i].end());
    }
    for(int i=1;i<=gro;i++){//排序去重
        for(int j=0;j<pa[i].size();j++){
            int v=pa[i][j];
            in[v]++;
        }
    }
    for(int i=1;i<=gro;i++){
        if(in[i]==0) q.push(i);
    }
    //只有更长的时候替换方案数 相同的时候相加 更短的时候不管
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=0;i<pa[u].size();i++){
            int v=pa[u][i];
            if(dp[v]<dp[u]+val[v]){
                dp[v]=dp[u]+val[v];
                sum[v]=sum[u];
            }
            else if(dp[v]==dp[u]+val[v]) 
                sum[v]=(sum[v]+sum[u])%x;
            in[v]--;
            if(in[v]==0) q.push(v);
        }
    }
    int maxn=-1e9,k=0;
    for(int i=1;i<=gro;i++){
        if(dp[i]>maxn)
            maxn=dp[i];
    }
    for(int i=1;i<=gro;i++){
        if(dp[i]==maxn)
        k=(k+sum[i])%x;
    }
    cout<<maxn<<'\n';
    cout<<k;
    return 0;
}