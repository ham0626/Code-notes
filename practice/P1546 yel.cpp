#include<bits/stdc++.h>
using namespace std;
int n;
int mapp[105][105],fa[105];
int head[105];
struct Node{
    int fro,to,nxt,val;
}edge[10005];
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
    int cnt=1;
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            cin>>mapp[i][j];
            edge[cnt].fro=i,edge[cnt].to=j,edge[cnt].val=mapp[i][j];
            edge[cnt].nxt=head[i];
            head[i]=cnt;
            cnt++;
        }
    }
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