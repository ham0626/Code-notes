#include<bits/stdc++.h>
using namespace std;
int n,p,c;
int cnt=1;
int num[505],head[805],cow[805];
long long dis[805];//牛在位置的编号
//凑出面值i最少需要几张邮票
struct Node{
    int fro,to,nxt,val;
}edge[3005];
priority_queue<pair<int,int>> q;
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=w;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>p>>c;
    for(int i=1;i<=n;i++) cin>>num[i],cow[num[i]]++;
    for(int i=1;i<=c;i++){
        int u,v,w;
        cin>>u>>v>>w;
        add(u,v,w);
    }
    long long ans=LLONG_MAX;
    for(int i=1;i<=p;i++){
        fill(dis+1,dis+p+1,LLONG_MAX);
        dis[i]=0;
        q.push({-dis[i],i});
        while(!q.empty()){
            int u=q.top().second;
            q.pop();
            for(int j=head[u];j;j=edge[j].nxt){
                int v=edge[j].to;
                int w=edge[j].val;
                if(dis[v]>dis[u]+w){
                    dis[v]=dis[u]+w;
                    q.push({-dis[v],v});
                }
            }
        }
        long long sum=0;
        for(int i=1;i<=p;i++){
            if(dis[i]!=LLONG_MAX) sum+=dis[i]*cow[i];
        }
        ans=min(ans,sum);
    }
    cout<<ans;
    return 0;
}