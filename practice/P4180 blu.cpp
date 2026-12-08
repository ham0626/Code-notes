#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+5;
int n,m;
int cnt=1,cnt2=2,num=1;
int timer;
int head[MAXN],fa[MAXN],head2[MAXN];
int dfn[MAXN],val[MAXN],top[MAXN],dep[MAXN],rnk[MAXN];
int son[MAXN],siz[MAXN],ufa[MAXN],id[MAXN];
struct Node{
    int fro,to,nxt,val;
    int used;
}edge[6*MAXN];
struct Node2{//生成树dfs
    int fro,to,nxt,val,id;
}edge2[6*MAXN];
struct res{
    int mxx,sec;
}tree[4*MAXN];
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=w;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
void add2(int u,int v,int w){
    edge2[cnt2].fro=u,edge2[cnt2].to=v,edge2[cnt2].val=w;
    edge2[cnt2].nxt=head2[u];
    edge2[cnt2].id=num;
    head2[u]=cnt2;
    cnt2++;
    edge2[cnt2].fro=v,edge2[cnt2].to=u,edge2[cnt2].val=w;
    edge2[cnt2].nxt=head2[v];
    edge2[cnt2].id=num;
    head2[v]=cnt2;
    cnt2++;
    num++;
    return;
}
bool comp(Node x,Node y){
    return x.val<y.val;
}
int find(int x){
    if(fa[x]==x) return x;
    else return fa[x]=find(fa[x]);
}
void dfs1(int u,int f){
    siz[u]=1;
    dep[u]=dep[f]+1;
    ufa[u]=f;
    for(int i=head2[u];i;i=edge2[i].nxt){
        int v=edge2[i].to;
        if(v==ufa[u]) continue;
        val[v]=edge2[i].val;
        id[edge2[i].id]=i;
        dfs1(v,u);
        siz[u]+=siz[v];
        if(siz[v]>siz[son[u]]) son[u]=v;
    }
    return;
}
void dfs2(int u,int t){
    dfn[u]=++timer;
    rnk[timer]=val[u];
    top[u]=t;
    if(son[u]!=0) dfs2(son[u],t);
    for(int i=head2[u];i;i=edge2[i].nxt){
        int v=edge2[i].to;
        if(v==son[u]) continue;
        if(v==ufa[u]) continue;
        dfs2(v,v);
    }
    return;
}
void build(int u,int l,int r){
    if(l==r){
        tree[u].mxx=rnk[l];
        tree[u].sec=-1;
        return;
    }
    int mid=(l+r)/2;
    build(2*u,l,mid);
    build(2*u+1,mid+1,r);
    tree[u].mxx=max(tree[2*u].mxx,tree[2*u+1].mxx);//最大
    tree[u].sec=max(tree[2*u].sec,tree[2*u+1].sec);//次大
    if(tree[2*u].mxx<tree[2*u+1].mxx) tree[u].sec=max(tree[u].sec,tree[2*u].mxx);
    if(tree[2*u].mxx>tree[2*u+1].mxx) tree[u].sec=max(tree[u].sec,tree[2*u+1].mxx);
    return;
}
res merge(res a,res b){
    res c;
    c.mxx=max(a.mxx,b.mxx);
    c.sec=max(a.sec,b.sec);
    if(a.mxx<b.mxx) c.sec=max(c.sec,a.mxx);
    if(b.mxx<a.mxx) c.sec=max(c.sec,b.mxx);
    return c;
}
res query0(int u,int l,int r,int x,int y){
    res ans;
    ans.mxx=-1,ans.sec=-1;
    if(x>y) return ans;
    if(x<=l&&r<=y){
        return tree[u];
    }
    int mid=(l+r)/2;
    if(x<=mid) ans=merge(ans,query0(2*u,l,mid,x,y));
    if(y>mid) ans=merge(ans,query0(2*u+1,mid+1,r,x,y));
    return ans;
}
res query(int x,int y){
    res ans;
    ans.mxx=-1,ans.sec=-1;
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        ans=merge(ans,query0(1,1,n,dfn[top[x]],dfn[x]));
        x=ufa[top[x]];
    }
    if(dep[x]>dep[y]) swap(x,y);
    ans=merge(ans,query0(1,1,n,dfn[x]+1,dfn[y]));
    return ans;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        add(u,v,w);
    }
    sort(edge+1,edge+cnt,comp);
    long long sum=0;
    for(int i=1;i<cnt;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        if(find(u)!=find(v)){
            fa[find(u)]=fa[find(v)];
            edge[i].used=1;//树边
            sum+=edge[i].val;
            add2(u,v,edge[i].val);
        }
    }
    dfs1(1,0);
    dfs2(1,1);
    build(1,1,n);
    long long diff=0;
    long long re=LLONG_MAX;
    for(int i=1;i<cnt;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        if(edge[i].used==0){//非树边
            res w=query(u,v);
            if(w.mxx!=-1&&w.mxx<edge[i].val)  diff=sum+edge[i].val-w.mxx;
            else if(w.sec!=-1&&w.sec<edge[i].val) diff=sum+edge[i].val-w.sec;
            else continue;
            re=min(re,diff);
        }
    }
    cout<<re;
    return 0;
}