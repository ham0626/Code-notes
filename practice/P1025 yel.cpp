#include<bits/stdc++.h>
using namespace std;
int n,k;
int dp[205][205];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>k;
    dp[0][0]=1;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=k;j++)
        if(i>=j)
        dp[i][j]=dp[i-1][j-1]+dp[i-j][j];
        //有一个部分是1 一个1都没有(每部分都-1)
    }
    cout<<dp[n][k];
    return 0;
}