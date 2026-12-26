#include<bits/stdc++.h>
using namespace std;
int n;
int hei[105][105],sum[105],cnt[105];
int ok[10005],dp[10005];//能不能拼出高度是h的
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++){
        int x;
        int num=1;
        while(cin>>x&&x!=-1){
            hei[i][num]=x;
            sum[i]+=x;
            num++;
        }
        cnt[i]=num-1;
    }
    for(int i=1;i<=n;i++){
        memset(dp,0,sizeof(dp));//能去哪些高度
        dp[0]=1;
        for(int k=1;k<=cnt[i];k++){               
        for(int h=sum[i];h>=hei[i][k];h--){
            if(dp[h-hei[i][k]]) dp[h]=1;
        }
    }
    for(int h=0;h<=sum[i];h++)
        if(dp[h]) ok[h]++;
    }
    for(int h=10000;h>=0;h--){
        if(ok[h]==n){//哪些都能到
            cout<<h; 
            return 0;
        }
    }
    return 0;
}