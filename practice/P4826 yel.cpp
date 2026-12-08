#include<bits/stdc++.h>
using namespace std;
int n;
int dis[2005],num[2005];
bool vis[2005];
priority_queue<pair<int,int>> q;//距离 序号
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>num[i];
    for(int i=2;i<=n;i++){
        dis[i]=num[i]^num[1];
    }//不能初始化true
    q.push({0,1});
    long long sum=0;
    while(!q.empty()){
        int d=q.top().first;
        int u=q.top().second;
        q.pop();
        if(vis[u]==true) continue;//已经在队里面了
        vis[u]=true;
        sum+=d;//最大距离
        for(int i=1;i<=n;i++){
            if(vis[i]==false){
                if(dis[i]<num[i]^num[u]){
                    dis[i]=num[i]^num[u];
                    q.push({dis[i],i});
                }
            }
        }
    }
    cout<<sum;
    return 0;
}