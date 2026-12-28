#include<bits/stdc++.h>
using namespace std;
int n,m;
int wei[2005],dp[4000005];//先对所有都能用的dp一次
//然后不用某个的可以倒推出来
int pla[4000005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    dp[0]=1;
    for(int i=1;i<=n;i++) cin>>wei[i];
    for(int i=1;i<=n;i++){
        for(int j=m;j>=wei[i];j--){
            dp[j]=(dp[j]+dp[j-wei[i]])%10;//最先加的就是dp[0]
            //后面跑的时候才开始往上加(dep[wei]才有值)
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++) pla[j]=0;
        pla[0]=1;
        for(int j=1;j<=wei[i];j++)
            pla[j]=dp[j];
        for(int j=wei[i];j<=m;j++){
            pla[j]=(dp[j]-pla[j-wei[i]]+10)%10;//减去用了的
            //防止负数
        }
        for(int j=1;j<=m;j++)
            cout<<pla[j]%10;
        cout<<'\n';
    }
    return 0;;
}