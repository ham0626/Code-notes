#include<bits/stdc++.h>
using namespace std;
const int MAXN=10005;
int n;
int cnt=1;
int wat[MAXN],fa[MAXN],head[MAXN];
struct Node{
    int fro,to,nxt,val;
}edge[20*MAXN];
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
}
bool comp(Node x,Node y){
    return x.val<y.val;
}
int find(int x){
    if(fa[x]==x) return fa[x];
    else return fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=n;i++)
        cin>>wat[i];
    for(int i=1;i<n;i++){
        for(int j=1;j<=n;j++){
            int w;
            cin>>w;
            add(i,j,w);
        }
    }
    for(int i=1;i<=n;i++) add(0,i,wat[i]);
    sort(edge+1,edge+cnt,comp);
    long long ans=0;
    for(int i=1;i<cnt;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        if(find(u)!=find(v)){
            fa[find(u)]=fa[find(v)];
            ans+=edge[i].val;
        }
    }
    cout<<ans;
    return 0;
}