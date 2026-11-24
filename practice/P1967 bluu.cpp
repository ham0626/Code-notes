#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e4+5;
int n,m,q;
int gro;
int head[MAXN],head2[MAXN];
int val[MAXN],belong[MAXN],fa[MAXN];
int dep[MAXN],up[MAXN][30],mn[MAXN][30];
struct Node{
    int fro,to,nxt,val;
}edge[100005];
struct Node2{
    int fro,to,nxt,val;
}edge2[100005];
bool comp(Node x,Node y){
    return x.val>y.val;//最大生成树
}
int find(int x){
    if(x==fa[x]) return x;
    else return fa[x]=find(fa[x]);
}
void dfs(int u,int f){
    belong[u]=gro;
    dep[u]=dep[f]+1;
    up[u][0]=f;
    mn[u][0]=val[u];
    for(int i=1;i<=25;i++){
        up[u][i]=up[up[u][i-1]][i-1];
        mn[u][i]=min(mn[u][i],mn[up[u][i-1]][i-1]);//最小边
        mn[u][i]=min(mn[u][i-1],mn[up[u][i-1]][i-1]);
    }
    for(int i=head2[u];i;i=edge2[i].nxt){
        int v=edge2[i].to;
        if(v==f) continue;
        val[v]=edge2[i].val;
        dfs(v,u);
    }
    return;
}
int LCA(int a,int b){
    int ans=0x3f3f3f3f;
    if(dep[a]<dep[b]) swap(a,b);
    for(int i=25;i>=0;i--){
        int v=up[a][i];
        if(dep[v]>=dep[b])
            ans=min(ans,mn[a][i]),a=v;
    }
    if(a==b) return ans;
    for(int i=25;i>=0;i--){
        if(up[a][i]!=up[b][i]){
            ans=min(ans,mn[a][i]);
            ans=min(ans,mn[b][i]);
            a=up[a][i],b=up[b][i];
        }
    }
    ans=min(ans,mn[a][0]);
    ans=min(ans,mn[b][0]);
    return ans;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(mn,0x3f3f3f3f,sizeof(mn));
    cin>>n>>m;
    int cnt=1;
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=m;i++){
        int x,y,z;
        cin>>x>>y>>z;
        edge[cnt].fro=x,edge[cnt].to=y,edge[cnt].val=z;
        edge[cnt].nxt=head[x];
        head[x]=cnt;
        cnt++;
        edge[cnt].fro=y,edge[cnt].to=x,edge[cnt].val=z;
        edge[cnt].nxt=head[y];
        head[y]=cnt;
        cnt++;
    }
    sort(edge+1,edge+cnt,comp);
    int num=1;
    for(int i=1;i<cnt;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        int w=edge[i].val;
        if(find(u)!=find(v)){
            fa[find(u)]=find(v);
            edge2[num].fro=u,edge2[num].to=v,edge2[num].val=w;
            edge2[num].nxt=head2[u];
            head2[u]=num;
            num++;
            edge2[num].fro=v,edge2[num].to=u,edge2[num].val=w;
            edge2[num].nxt=head2[v];
            head2[v]=num;
            num++;
        }
    }
    cin>>q;
    for(int i=1;i<=n;i++){
        if(dep[i]==0){
            gro++;
            dfs(i,0);
        }
    }
    for(int i=1;i<=q;i++){
        int x,y;
        cin>>x>>y;
        if(belong[x]!=belong[y]) cout<<"-1"<<'\n';
        else cout<<LCA(x,y)<<'\n';
    }
    return 0;
}