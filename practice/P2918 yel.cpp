#include<bits/stdc++.h>
using namespace std;
int n,h;
int wei[105],val[105];
int dp[55005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(dp,0x3f3f3f3f,sizeof(dp));
    cin>>n>>h;
    dp[0]=0;
    int maxx=0;
    for(int i=1;i<=n;i++) cin>>wei[i]>>val[i],maxx=max(maxx,wei[i]);
    for(int i=1;i<=n;i++){
        for(int j=wei[i];j<=h+maxx;j++){
            dp[j]=min(dp[j],dp[j-wei[i]]+val[i]);
        }
    }
    int ans=0x3f3f3f3f;
    for(int i=h;i<=h+maxx;i++) ans=min(dp[i],ans);
    cout<<ans;
    return 0;
}