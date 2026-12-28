#include<bits/stdc++.h>
using namespace std;
const int OFF=3000,NEG=-1000000000;
int n,v;
int task[35][2];
int dp[6005], ndp[6005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin>>n>>v;
    for(int i=1;i<=n;i++) cin>>task[i][0]>>task[i][1];
    for(int d=0;d<=6000;d++) dp[d]=NEG;
    dp[OFF]=0;
    for(int i=1;i<=n;i++){
        int da=task[i][0]-task[i][1];   // A-B 的变化
        int db=task[i][0]+task[i][1];   // A+B 的变化
        for(int d=0;d<=6000;d++) ndp[d]=dp[d];        // 不选
        for(int d=0;d<=6000;d++){                       // 选
            if(dp[d]==NEG) continue;
            int nd=d+da;
            if(nd<0||nd>6000) continue;
            ndp[nd]=max(ndp[nd],dp[d]+db);
        }
        for(int d=0; d<=6000; d++) dp[d] = ndp[d];
    }
    int ans=INT_MAX;
    for(int d=0;d<=6000;d++)
        if(dp[d]>=v)
            ans=min(ans,abs(d-OFF));
    if(ans==INT_MAX) cout<<-1;
    else cout<<ans;
    return 0;
}