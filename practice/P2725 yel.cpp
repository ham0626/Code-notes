#include<bits/stdc++.h>
using namespace std;
int n,k;
int pos[55],dp[2000005];
//凑出面值i最少需要几张邮票
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>k>>n;
    memset(dp,0x3f,sizeof(dp));
    dp[0]=0;
    for(int i=1;i<=n;i++) cin>>pos[i];//面值
    for(int i=1;i<=2000000;i++){
        for(int j=1;j<=n;j++)
        if(i>=pos[j])
        dp[i]=min(dp[i],dp[i-pos[j]]+1);
    }
    for(int i=1;i<=2000000;i++){
        if(dp[i]>k){
            cout<<i-1;
            return 0;
        }
    }
    return 0;
}