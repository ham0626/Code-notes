#include<bits/stdc++.h>
using namespace std;
int n,m,a,b;
int head[2005];
double dis[2005];
struct Node{
    int fro,to,nxt,val;
}edge[200005];
priority_queue<pair<double,int>> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++) dis[i]=1e100;
    int cnt=1;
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
    cin>>a>>b;
    dis[b]=100;
    q.push({-dis[b],b});
    while(!q.empty()){
        int cur=q.top().second;
        q.pop();
        for(int i=head[cur];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(dis[v]>dis[cur]/(1.0-w*0.01)){
                dis[v]=dis[cur]/(1.0-w*0.01);
                q.push({-dis[v],v});
            }
        }
    }
    cout<<fixed<<setprecision(8)<<dis[a];
    return 0;
}