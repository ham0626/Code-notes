#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+5;
int n,m,q;
int num=1e5+5;
int fa[2*MAXN],head[2*MAXN],up[2*MAXN][25],dep[2*MAXN];
int val[10*MAXN];
struct Node{
    int fro,to,nxt,val;
}edge[3*MAXN];
struct reNode{
    int fro,to,nxt;
}reedge[2*MAXN];//重构树
int find(int x){
    if(fa[x]==x) return x;
    else return fa[x]=find(fa[x]);
}
bool comp(Node x,Node y){
    return x.val<y.val;
}
void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    up[u][0]=fa;
    for(int i=1;i<=20;i++)
        up[u][i]=up[up[u][i-1]][i-1];
    for(int i=head[u];i;i=reedge[i].nxt){
        int v=reedge[i].to;
        if(v==fa) continue;
        dep[v]=dep[u]+1;
        dfs(v,u);
    }
    return;
}
int LCA(int a,int b){
    if(dep[a]<dep[b]) swap(a,b);
    for(int i=20;i>=0;i--){
        int v=up[a][i];
        if(dep[v]>=dep[b])
            a=v;
    }
    if(a==b) return a;
    for(int i=20;i>=0;i--){
        if(up[a][i]!=up[b][i]){
            a=up[a][i];
            b=up[b][i];
        }
    }
    return up[a][0];
}
void recon(){
    int sum=1;
    for(int i=1;i<=m;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        if(find(u)!=find(v)){
            int ru=find(u),rv=find(v);
            fa[ru]=fa[rv]=fa[num]=num;
            val[num]=edge[i].val;
            //lca是父亲找儿子
            reedge[sum].fro=num,reedge[sum].to=ru;
            reedge[sum].nxt=head[num];
            head[num]=sum;
            sum++;
            reedge[sum].fro=num,reedge[sum].to=rv;
            reedge[sum].nxt=head[num];
            head[num]=sum;
            sum++;
            num++;//确保num是同一个
        }
    }
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=200005;i++) fa[i]=i;
    int cnt=1;
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
        cnt++;
    }
    sort(edge+1,edge+cnt,comp);
    recon();
    for(int i=1;i<=num;i++) 
        if(fa[i]==i) 
        dfs(i,0);
    cin>>q;
    for(int i=1;i<=q;i++){
        int a,b;
        cin>>a>>b;
        int l=LCA(a,b);
        if(find(a)!=find(b)) cout<<"impossible"<<'\n';
        else if(l==0) cout<<"impossible"<<'\n';
        else cout<<val[l]<<'\n';
    }
    return 0;
}