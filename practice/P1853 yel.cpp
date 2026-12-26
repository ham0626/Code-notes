#include<bits/stdc++.h>
using namespace std;
int s,n,d;
int wei[15],val[15];
int dp[1000005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>s>>n>>d;
    for(int i=1;i<=d;i++) cin>>wei[i]>>val[i],wei[i]/=1000;
    while(n--){
        memset(dp,0,sizeof(dp));
        int c=s/1000;
        for(int i=1;i<=d;i++){
            for(int j=wei[i];j<=c;j++){
                dp[j]=max(dp[j],dp[j-wei[i]]+val[i]);
            }
        }
        s+=dp[c];//利息最多赚多少
    }
    cout<<s;
    return 0;
}