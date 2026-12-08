#include<bits/stdc++.h>
using namespace std;
int n,c;
int head[2005],dis[2005];
bool vis[2005];
struct Node{
    int x,y;
}po[2005];
priority_queue<pair<int,int>> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(dis,0x3f3f3f3f,sizeof(dis));
    cin>>n>>c;
    for(int i=1;i<=n;i++)
        cin>>po[i].x>>po[i].y;
    dis[1]=0;
    for(int i=2;i<=n;i++){
        int l=(po[i].x-po[1].x)*(po[i].x-po[1].x)+(po[i].y-po[1].y)*(po[i].y-po[1].y);
        if(l>=c) dis[i]=l;
    }
    q.push({0,1});
    long long sum=0;
    long long ans=0;
    while(!q.empty()){
        int d=-q.top().first;//当前最短长度
        int u=q.top().second;//要去的点
        q.pop();
        if(vis[u]==true) continue;
        vis[u]=true;
        sum+=d;
        ans++;
        for(int i=1;i<=n;i++){
            if(vis[i]==false){
                int dd=(po[i].x-po[u].x)*(po[i].x-po[u].x)+(po[i].y-po[u].y)*(po[i].y-po[u].y);
                if(dd>=c){
                    dis[i]=min(dis[i],dd);
                    q.push({-dis[i],i});
                }
            }
        }
    }
    if(ans==n) cout<<sum;
    else cout<<"-1";
    return 0;
}