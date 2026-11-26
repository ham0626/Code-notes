#include<bits/stdc++.h>
using namespace std;
int n;
int san[1005];
int s[1005],dp[1005];//前缀和
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) dp[i]=-1;
    for(int i=1;i<=n;i++)
        cin>>san[i];
    for(int i=1;i<=n;i++)
        s[i]=s[i-1]+san[i];
    for(int i=1;i<=n;i++){
        for(int j=0;j<i;j++){
            if(dp[j]>=0&&s[i]-s[j]>=0) dp[i]=max(dp[i],dp[j]+1);
        }
    }
    if(dp[n]>=0) cout<<dp[n];
    else cout<<"Impossible";
    return 0;
}