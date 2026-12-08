#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+5;
int n,m;
int top,gro,timer;
int cnt=1;
int head[MAXN];
int dfn[MAXN],low[MAXN],belong[MAXN],stk[MAXN];
bool instk[MAXN],vis[MAXN];
struct Node{
    int fro,to,nxt;
}edge[100005];
vector<int> scc[MAXN];
void add(int u,int v){
    edge[cnt].fro=u,edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
}
void tarjan(int u){
    dfn[u]=low[u]=++timer;
    instk[u]=true;
    stk[++top]=u;
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(dfn[v]==false){
            tarjan(v);
            low[u]=min(low[u],low[v]);
        }
        else if(instk[v]==true)
            low[u]=min(low[u],dfn[v]);
    }
    if(dfn[u]==low[u]){
        gro++;
        while(true){
            int x=stk[top--];
            belong[x]=gro;
            instk[x]=false;
            scc[gro].push_back(x);
            if(x==u) break;
        }
    }
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        add(u,v);
    }
    for(int i=1;i<=n;i++){
        if(dfn[i]==0) tarjan(i);
    }
    cout<<gro<<'\n';
    for(int i=1;i<=gro;i++)
        sort(scc[i].begin(),scc[i].end());
    for(int i=1;i<=n;i++){
        int v=belong[i];
        if(vis[v]==false){
            vis[v]=true;
            for(int j=0;j<scc[v].size();j++)
            cout<<scc[v][j]<<" ";
            cout<<'\n';
        }
    }
    return 0;
}