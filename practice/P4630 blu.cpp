#include<bits/stdc++.h>
using namespace std;
int n,m;
int timer,gro,top;
long long ans=0;
long long tot;//一棵大子树有多少个真城市
//圆方树:一般图上两点之间的简单路径不唯一
//->树上路径唯一
const int MAXN=100005;
long long w[2*MAXN];
//路过一个假点，就要加这个块里有几个真点
//真点就-1
int vis[2*MAXN];
int head[MAXN],head2[2*MAXN];
int dfn[MAXN],low[MAXN],rot[MAXN];
int stk[4*MAXN],mark[4*MAXN];
long long siz[2*MAXN];
struct Node{
    int fro,to,nxt;
}edge[4*MAXN];
struct Node2{
    int fro,to,nxt;
}edge2[8*MAXN];
vector<int> son[2*MAXN];
//对每一个c 抓左边一个s 右边一个f
//siz[u]:以u为根往下这一坨里有几个真城市。
//方法数+=s的siz*f的siz
void tarjan(int u,int fa){
    dfn[u]=low[u]=++timer;
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(i==(fa^1)) continue;
        if(dfn[v]==0){
            stk[++top]=i;
            tarjan(v,i);
            low[u]=min(low[u],low[v]);
            if(low[v]>=dfn[u]){
                gro++;
                while(true){
                    int x=stk[top--];
                    int uu=edge[x].fro;
                    int vv=edge[x].to;
                    if(mark[uu]!=gro){
                        mark[uu]=gro;
                        son[gro].push_back(uu);
                    }
                    if(mark[vv]!=gro){
                        mark[vv]=gro;
                        son[gro].push_back(vv);
                    }
                    if(x==i) break;
                }
            }
        }
        else{
            if(dfn[v]<dfn[u]){
                stk[++top]=i;
                low[u]=min(low[u],dfn[v]);
            }
        }
    }
}
void predfs(int u,int f){
    siz[u]=(u<=n);
    vis[u]=1;
    for(int i=head2[u];i;i=edge2[i].nxt){
        int v=edge2[i].to;
        if(v==f) continue;
        predfs(v,u);
        siz[u]+=siz[v];
    }
    return;
}
void dfs(int u,int f){
    long long no=1LL*(tot-siz[u])*(tot-siz[u]-1);
    //只在父亲
    for(int i=head2[u];i;i=edge2[i].nxt){
        int v=edge2[i].to;
        if(v==f) continue;
        no+=1LL*siz[v]*(siz[v]-1);//只在儿子
        dfs(v,u);
    }
    ans+=1LL*w[u]*(1LL*tot*(tot-1)-no);
    //必须经过u的所有线路数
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
        edge[cnt].fro=v,edge[cnt].to=u;
        edge[cnt].nxt=head[v];
        head[v]=cnt;
        cnt++;
    }
    for(int i=1;i<=n;i++){
        if(dfn[i]==0) tarjan(i,0);
    }
    for(int i=1;i<=n;i++) w[i]=-1;//所有真城市
    int num=1;
    for(int i=1;i<=gro;i++){
        w[n+i]=son[i].size();//假点算的时候需要里面含的真城市数
        //在自己属于的假点已经被加过了
        //夹在路中间的：左右两个假点各算它一次 = 2 次 → 多 1
        //在两头的 s、f：只有一个假点算它一次 = 1 次 → 多 1
        for(int j=0;j<son[i].size();j++){
            int t=son[i][j];
            edge2[num].fro=i+n,edge2[num].to=t;
            edge2[num].nxt=head2[i+n];
            head2[i+n]=num;
            num++;
            edge2[num].fro=t,edge2[num].to=i+n;
            edge2[num].nxt=head2[t];
            head2[t]=num;
            num++;
        }
    }
    int numm=1;
    for(int i=1;i<=n+gro;i++){
        if(!vis[i]){
            predfs(i,0);
            tot=siz[i];
            dfs(i,0);
            rot[numm]=i;
            numm++;
        }
    }
    cout<<ans;
    return 0;
}