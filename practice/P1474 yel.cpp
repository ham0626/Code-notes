#include<bits/stdc++.h>
using namespace std;
int v,n;
int val[30];
long long dp[10005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>v>>n;
    dp[0]=1;
    for(int i=1;i<=v;i++) cin>>val[i];
    for(int i=1;i<=v;i++){
        for(int j=val[i];j<=n;j++){
            dp[j]=dp[j]+dp[j-val[i]];
        }
    }
    cout<<dp[n];
    return 0;
}