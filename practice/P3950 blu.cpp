#include<bits/stdc++.h>
using namespace std;
const int MAXN=3e5+5;
int n,m;
int timer;
int head[MAXN];
int son[MAXN],siz[MAXN],fa[MAXN],dep[MAXN];
int dfn[MAXN],top[MAXN];
int war[MAXN*2];//存深度更深的点
int tree[4*MAXN],lazy[4*MAXN];
struct Node{
    int fro,to,nxt;
}edge[2*MAXN];
void dfs1(int u,int f){
    fa[u]=f;
    dep[u]=dep[f]+1;
    siz[u]=1;
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(v==f) continue;
        dfs1(v,u);
        siz[u]+=siz[v];
        if(siz[v]>siz[son[u]]) son[u]=v;
    }
    return;
}
void dfs2(int u,int t){
    dfn[u]=++timer;
    top[u]=t;
    if(son[u]!=0) dfs2(son[u],t);
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(v==fa[u]) continue;
        if(v==son[u]) continue;
        dfs2(v,v);
    }
    return;
}
void pushdown(int u,int l,int r){
    int k=lazy[u];
    if(k==0) return;
    lazy[2*u]+=k,lazy[2*u+1]+=k;
    int mid=(l+r)/2;
    tree[2*u]+=(mid-l+1)*k;
    tree[2*u+1]+=(r-mid)*k;
    lazy[u]=0;
}
void update0(int u,int l,int r,int x,int y,int k){//开战
    if(x<=l&&r<=y){
        tree[u]+=(r-l+1)*k;
        lazy[u]=lazy[u]+k;
        return;
    }
    pushdown(u,l,r);
    int mid=(l+r)/2;
    if(x<=mid) update0(2*u,l,mid,x,y,k);
    if(y>mid) update0(2*u+1,mid+1,r,x,y,k);
    tree[u]=tree[2*u]+tree[2*u+1];
    return;
}
void update(int x,int y,int k){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        update0(1,1,n,dfn[top[x]],dfn[x],k);
        x=fa[top[x]];
    }
    if(dep[x]>dep[y]) swap(x,y);
    if(x!=y) update0(1,1,n,dfn[x]+1,dfn[y],k);
    return;
}
int query0(int u,int l,int r,int x,int y){
    int sum=0;
    if(x<=l&&r<=y)
        return tree[u];
    int mid=(l+r)/2;
    if(x<=mid) sum+=query0(2*u,l,mid,x,y);
    if(y>mid) sum+=query0(2*u+1,mid+1,r,x,y);
    return sum;
}
int query(int x,int y){
    int sum=0;
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        sum+=query0(1,1,n,dfn[top[x]],dfn[x]);
        x=fa[top[x]];
    }
    if(dep[x]>dep[y]) swap(x,y);
    if(x!=y) sum+=query0(1,1,n,dfn[x]+1,dfn[y]);
    return sum;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int cnt=1;
    for(int i=1;i<=n-1;i++){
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
    dfs1(1,0);
    dfs2(1,1);
    int num=1;
    for(int i=1;i<=m;i++){
        char op;
        cin>>op;
        if(op=='Q'){//查询
            int p,q;
            cin>>p>>q;
            int x=query(p,q);
            if(x==0) cout<<"Yes"<<'\n';
            else cout<<"No"<<'\n';
        }
        else if(op=='C'){//开战
            int p,q;
            cin>>p>>q;
            if(dep[p]<dep[q]) swap(p,q);//p深
            war[num]=p;
            num++;
            update(p,q,1);
        }
        else{//第x次战争停战
            int x;
            cin>>x;
            x=war[x];
            update0(1,1,n,dfn[x],dfn[x],-1);
        }
    }
    return 0;
}