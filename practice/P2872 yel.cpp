#include<bits/stdc++.h>
using namespace std;
int n,m;
int cnt=1;
int fa[1005];
bool vis[1005];
double dis[1005];
//每个点到当前成树的点的最小值
struct Node{
    double x,y;
}po[1005];
struct node{
    int fro,to,nxt;
    double val;
}edge[1000005];
bool comp(node x,node y){
    return x.val<y.val;
}
int find(int x){
    if(x==fa[x]) return x;
    else return fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=n;i++){
        double x,y;
        cin>>x>>y;
        po[i].x=x,po[i].y=y;
    }
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        fa[find(u)]=fa[find(v)];
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<i;j++){
            if(find(i)!=find(j)){
                edge[cnt].fro=i,edge[cnt].to=j,edge[cnt].val=sqrt((po[i].x-po[j].x)*(po[i].x-po[j].x)+(po[i].y-po[j].y)*(po[i].y-po[j].y));
                cnt++;
            }
        }
    }
    sort(edge+1,edge+cnt,comp);
    double sum=0;
    for(int i=1;i<cnt;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        if(find(u)!=find(v)){
            fa[find(u)]=fa[find(v)];
            sum+=edge[i].val;
        }
    }
    cout<<fixed<<setprecision(2)<<sum;
    return 0;
}