#include<bits/stdc++.h>
using namespace std;
int n,m,x;
int cnt1=1,cnt2=1;
int head1[1005],head2[1005];
int dis1[1005],dis2[1005];
long long dis[1005];
struct Node1{
    int fro,to,nxt,val;
}edge1[200005];
struct Node2{
    int fro,to,nxt,val;
}edge2[200005];
priority_queue<pair<int,int>> q;
void add1(int u,int v,int w){//去
    edge1[cnt1].fro=u,edge1[cnt1].to=v,edge1[cnt1].val=w;
    edge1[cnt1].nxt=head1[u];
    head1[u]=cnt1;
    cnt1++;
    return;
}
void add2(int u,int v,int w){//去
    edge2[cnt2].fro=u,edge2[cnt2].to=v,edge2[cnt2].val=w;
    edge2[cnt2].nxt=head2[u];
    head2[u]=cnt2;
    cnt2++;
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(dis1,0x3f3f3f3f,sizeof(dis1));
    memset(dis2,0x3f3f3f3f,sizeof(dis2));
    cin>>n>>m>>x;
    for(int i=1;i<=m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        add1(u,v,w);
        add2(v,u,w);
    }
    dis1[x]=0;
    q.push({-dis1[x],x});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        for(int i=head1[u];i;i=edge1[i].nxt){
            int v=edge1[i].to;
            int w=edge1[i].val;
            if(dis1[v]>dis1[u]+w){
                dis1[v]=dis1[u]+w;
                q.push({-dis1[v],v});
            }
        }
    }
    dis2[x]=0;
    q.push({-dis2[x],x});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        for(int i=head2[u];i;i=edge2[i].nxt){
            int v=edge2[i].to;
            int w=edge2[i].val;
            if(dis2[v]>dis2[u]+w){
                dis2[v]=dis2[u]+w;
                q.push({-dis2[v],v});
            }
        }
    }
    long long ans=LLONG_MIN;
    for(int i=1;i<=n;i++){
        dis[i]=1LL*dis1[i]+dis2[i];
        ans=max(ans,dis[i]);
    }
    cout<<ans;
    return 0;
}