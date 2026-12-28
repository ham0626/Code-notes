#include<bits/stdc++.h>
using namespace std;
int n,m;
int cnt=1;
int fa[3005],head[3005],clo[3005],tmp[3005];
bool vis[3005];
int find(int x){
    if(fa[x]==x) return fa[x];
    else return fa[x]=find(fa[x]);
}
struct Node{
    int fro,to,nxt;
}edge[6005];
void add(int u,int v){
    edge[cnt].fro=u,edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int ans=0;
    for(int i=1;i<=3000;i++) fa[i]=i;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        add(u,v);
    }
    for(int i=1;i<=n;i++) cin>>clo[i];//先关->后关
    for(int i=n;i>=1;i--){//最后一个关
        int u=clo[i];
        vis[u]=true;
        ans++;
        for(int j=head[u];j;j=edge[j].nxt){
            int v=edge[j].to;
            if(vis[v]==true){
                if(fa[find(v)]!=fa[find(u)]) fa[find(v)]=fa[find(u)],ans--;
            }
        }
        tmp[i]=ans;
    }
    for(int i=1;i<=n;i++){
        if(tmp[i]!=1) cout<<"NO"<<'\n';
        else cout<<"YES"<<'\n';
    }
    return 0;
}