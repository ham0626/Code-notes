#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+5;
int n,q;
int head[MAXN];
int dep[MAXN],up[MAXN][32];
struct Node{
    int fro,to,nxt;
}edge[2*MAXN];
void dfs(int u,int f){
    dep[u]=dep[f]+1;
    up[u][0]=f;
    for(int i=1;i<=30;i++)
        up[u][i]=up[up[u][i-1]][i-1];
    for(int i=head[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        if(v==f) continue;
        dfs(v,u);
    }
    return;
}
int LCA(int a,int b){
    if(dep[a]<dep[b]) swap(a,b);
    for(int i=30;i>=0;i--){
        int v=up[a][i];
        if(dep[v]>=dep[b])
        a=v;
    }
    if(a==b) return b;
    for(int i=30;i>=0;i--){
        if(up[a][i]!=up[b][i])
        a=up[a][i],b=up[b][i];
    }
    return up[a][0];
}
bool check(int a,int b,int l){
    if(dep[a]<dep[b]) swap(a,b);//a更深
    int s1=dep[a]+dep[b]-2*dep[LCA(a,b)];
    int t1=LCA(a,l);
    int s2=abs(dep[a]+dep[l]-2*dep[t1]);
    int t2=LCA(b,l);
    int s3=abs(dep[b]+dep[l]-2*dep[t2]);
    if(s2+s3==s1) return true;
    else return false;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>q;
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
    dfs(1,0);
    for(int i=1;i<=q;i++){
        int a,b,c,d;
        cin>>a>>b>>c>>d;
        int l1=LCA(a,b);
        int l2=LCA(c,d);
        if(check(a,b,l2)==true||check(c,d,l1)==true) cout<<"Y"<<'\n';
        else cout<<"N"<<'\n';
    }
    return 0;
}