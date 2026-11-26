#include<bits/stdc++.h>
using namespace std;
int n,m;
//环要有3个点
long long mapp[105][105];//记边长
long long dp[105][105];//记最短路
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)
        mapp[i][j]=dp[i][j]=1e18;
    }
    for(int i=1;i<=m;i++){
        long long u,v,d;
        cin>>u>>v>>d;
        dp[u][v]=min(dp[u][v],d);
        dp[v][u]=min(dp[v][u],d);
        mapp[u][v]=dp[u][v];
        mapp[v][u]=dp[v][u];
    }
    long long ans=1e18;
    for(int k=1;k<=n;k++){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(i==j) continue;
                ans=min(ans,dp[i][j]+mapp[i][k]+mapp[k][j]);//确定能成环
                dp[i][j]=min(dp[i][j],dp[i][k]+dp[k][j]);//最短路
            }
        }
    }
    if(ans!=1e18) cout<<ans;
    else cout<<"No solution.";
    return 0;
}