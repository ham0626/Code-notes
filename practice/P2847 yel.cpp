#include<bits/stdc++.h>
using namespace std;
int n;
int head[1005];
long long dis[1005];
bool vis[1005];
struct Node{
    int x,y;
}po[1005];
priority_queue<pair<long long,int>> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(dis,0x3f3f3f3f,sizeof(dis));
    cin>>n;
    for(int i=1;i<=n;i++)
        cin>>po[i].x>>po[i].y;
    dis[1]=0;
    for(int i=2;i<=n;i++){
        dis[i]=(po[i].x-po[1].x)*(po[i].x-po[1].x)+(po[i].y-po[1].y)*(po[i].y-po[1].y);
        q.push({-dis[i],i});
    }
    long long sum=0;
    long long ans=0;
    while(!q.empty()){
        long long d=-q.top().first;//当前最短长度
        int u=q.top().second;//要去的点
        q.pop();
        if(vis[u]==true) continue;
        vis[u]=true;
        sum=max(sum,d);
        ans++;
        for(int i=1;i<=n;i++){
            if(vis[i]==false){
                long long dd=(po[i].x-po[u].x)*(po[i].x-po[u].x)+(po[i].y-po[u].y)*(po[i].y-po[u].y);
                if(dis[i]>dd){
                    dis[i]=dd;
                    q.push({-dis[i],i});
                }
            }
        }
    }
    cout<<sum;
    return 0;
}