#include<bits/stdc++.h>
using namespace std;
const int MAXN=5e5+5;
int n,m,s,p;
int timer,top,gro;
int num[MAXN];
int dfn[MAXN],low[MAXN],belong[MAXN],stk[MAXN];
bool instk[MAXN];
int val[MAXN],in[MAXN];
bool bar[MAXN];
int head[MAXN],head2[MAXN],dp[MAXN];
queue<int> q;
struct Node{
    int fro,to,nxt;
}edge[2*MAXN];
struct Node2{
    int fro,to,nxt;
}edge2[2*MAXN];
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
            val[gro]+=num[x];
            instk[x]=false;
            belong[x]=gro;
            if(x==u) break;
        }
    }
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int cnt=2;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        edge[cnt].fro=u,edge[cnt].to=v;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
    }
    for(int i=1;i<=n;i++) cin>>num[i];
    for(int i=1;i<=n;i++){
        if(dfn[i]==0) tarjan(i);
    }
    cin>>s>>p;
    int k;
    for(int i=1;i<=p;i++){
        cin>>k;
        bar[belong[k]]=true;
    }
    int cnt2=1;
    for(int i=1;i<cnt;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        if(belong[v]!=belong[u]){
            u=belong[u],v=belong[v];
            in[v]++;
            edge2[cnt2].fro=u,edge2[cnt2].to=v;
            edge2[cnt2].nxt=head2[u];
            head2[u]=cnt2;
            cnt2++;
        }
    }
    for(int i=1;i<=gro;i++) dp[i]=-1e9;
    dp[belong[s]]=val[belong[s]];
    for(int i=1;i<=gro;i++){
        if(in[i]==0) q.push(i);
    }
    while(!q.empty()){
        int cur=q.front();
        q.pop();
        for(int i=head2[cur];i;i=edge2[i].nxt){
            int v=edge2[i].to;
            in[v]--;
            dp[v]=max(dp[v],dp[cur]+val[v]);
            if(in[v]==0) q.push(v);
        }
    }
    int maxn=-1e9;
    for(int i=1;i<=gro;i++){
        if(bar[i]==true)//有可能走到的地方没有酒吧
        maxn=max(maxn,dp[i]);
    }
    cout<<maxn;
    return 0;
}