#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+5;
int n,w;
int timer;
int head[MAXN];
int num[MAXN];
int dep[MAXN],fa[MAXN],son[MAXN],siz[MAXN];
int dfn[MAXN],top[MAXN],rnk[MAXN];
long long tree[4*MAXN];
struct Node{
    int fro,to,nxt;
}edge[4*MAXN];
void dfs1(int u,int f){
    dep[u]=dep[f]+1;
    siz[u]=1;
    fa[u]=f;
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
    rnk[timer]=num[u];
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
void build(int u,int l,int r){
    if(l==r){
        tree[u]=rnk[l];
        return;
    }
    int mid=(l+r)/2;
    build(2*u,l,mid);
    build(2*u+1,mid+1,r);
    tree[u]=tree[2*u]+tree[2*u+1];
    return;
}
void update(int u,int l,int r,int x,int k){
    if(l==r){
        tree[u]+=k;
        return;
    }
    int mid=(l+r)/2;
    if(x<=mid) update(2*u,l,mid,x,k);
    else update(2*u+1,mid+1,r,x,k);
    tree[u]=tree[2*u]+tree[2*u+1];
    return;
}
long long query0(int u,int l,int r,int x,int y){
    long long ans=0;
    if(x<=l&&r<=y)
        return tree[u];
    int mid=(l+r)/2;
    if(x<=mid) ans+=query0(2*u,l,mid,x,y);
    if(y>mid) ans+=query0(2*u+1,mid+1,r,x,y);
    return ans;
}
long long query(int x,int y){
    long long ans=0;
    while(top[x]!=top[y]){
        if(dep[x]<dep[y]) swap(x,y);
        ans+=query0(1,1,n,dfn[top[x]],dfn[x]);
        x=fa[top[x]];
    }
    if(dep[x]>dep[y]) swap(x,y);
    ans+=query0(1,1,n,dfn[x],dfn[y]);
    return ans;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>w;
    for(int i=1;i<=w;i++){
        char op;
        cin>>op;
        if(op=='x'){//单点加
            int a,b;
            cin>>a>>b;
            update(1,1,n,a,b);
        }
        else{
            int a,b;
            cin>>a>>b;
            if(a>b) swap(a,b);
            cout<<query0(1,1,n,a,b)<<'\n';
        }
    }
    return 0;
}