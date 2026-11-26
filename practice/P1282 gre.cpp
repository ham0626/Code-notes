#include<bits/stdc++.h>
using namespace std;
int n;
//先把差控制到最小
int a[1005],b[1005];
int sumu,sumd;
int dp[1005][10050];//骨牌序号 差值+5000
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    memset(dp,0x3f3f3f3f3f,sizeof(dp));
    for(int i=1;i<=n;i++){
        cin>>a[i]>>b[i];
        sumu+=a[i];
        sumd+=b[i];
    }
    dp[0][5000]=0;
    for(int i=1;i<=n;i++){//上-a+b 下+a-b
        for(int j=0;j<=10000;j++){//上-下=上-下-2a+2b
            dp[i][j]=min(dp[i-1][j-(a[i]-b[i])],dp[i-1][j+(a[i]-b[i])]+1);
        }
    }
    int minn=1e9,cnt=1e9;
    for(int i=0;i<=10000;i++){
        if(dp[n][i]!=0x3f3f3f3f){
            minn=min(minn,abs(i-5000));
        }
    }
    for(int i=0;i<=10000;i++){
        if(abs(i-5000)==minn) cnt=min(cnt,dp[n][i]);
    }
    cout<<cnt;
    return 0;
}