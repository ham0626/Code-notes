#include<bits/stdc++.h>
using namespace std;
const int MAXN=16005;
int n,m;
int cnt=1,timer,top,gro;
int head[4*MAXN];
int dfn[4*MAXN],low[4*MAXN],belong[4*MAXN],stk[4*MAXN];
bool instk[4*MAXN];
bool check[4*MAXN];
vector<int> g[2*MAXN];
//2-SAT vs. 二分图染色
//二分图:两个阵营(2-SAT的特例)
//2-SAT能处理更复杂的依赖条件
//1~n n为真
struct Node{
    int fro,to,nxt;
}edge[80005];
void add(int u,int v){
    edge[cnt].fro=u,edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    return;
}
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
    }
    if(dfn[u]==low[u]){
        gro++;
        while(true){
            int x=stk[top--];
            instk[x]=false;
            belong[x]=gro;
            g[gro].push_back(x);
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
        //选u->不选v 不选v->选v同党另一个
        //选v->不选u 不选u->选u同党另一个
        add(u,v+2*n);
        add(v,u+2*n);
        if(u%2==0) add(u+2*n,u-1);
        else add(u+2*n,u+1);
        if(v%2==0) add(v+2*n,v-1);
        else add(v+2*n,v+1);
    }
    for(int i=1;i<=4*n;i++){
        if(dfn[i]==0) tarjan(i);
    }
    for(int i=1;i<=2*n;i++){
        if(belong[i]==belong[i+2*n]){
            cout<<"NIE";
            return 0;
        }
    }
    for(int i=1;i<=2*n;i+=2){
        if(belong[i]<belong[i+1]) cout<<i<<'\n';
        else cout<<i+1<<'\n';
    }
    return 0;
}