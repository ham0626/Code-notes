#include<bits/stdc++.h>
using namespace std;
int n;
int s[405],f[405];
int dp[800005];
//对每个s的和保留最大的f
//平移 确保s是正的
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int sumi=0,summ=0;
    memset(dp,-0x3f3f3f3f,sizeof(dp));
    for(int i=1;i<=n;i++){
        cin>>s[i]>>f[i];
        if(s[i]>0) summ+=s[i];
        else sumi+=s[i];
    }
    dp[400000]=0;
    for(int i=1;i<=n;i++){
        for(int j=400000+summ;j>=400000+sumi;j--){
            if(s[i]>0)
            dp[j]=max(dp[j],dp[j-s[i]]+f[i]);//正:先读大的
        }
        for(int j=400000+sumi;j<=400000+summ;j++){
            if(s[i]<0)
            dp[j]=max(dp[j],dp[j-s[i]]+f[i]);//负:先读小的
        }
    }
    int maxx=0;
    for(int j=400000;j<=400000+summ;j++){
        if(dp[j]>=0)
        maxx=max(maxx,dp[j]+j-400000);//s+f
    }
    cout<<maxx;
    return 0;
}