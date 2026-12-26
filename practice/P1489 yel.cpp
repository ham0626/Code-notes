#include<bits/stdc++.h>
using namespace std;
int n;
int blo[205];
int dp[205][8050];
//人数当容量 血量当价值
//二维的 01 背包（可行性）
//dp[i][j]=能不能选出 i 个兵、血量和恰好为j
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int sum=0;
    int peo=0;
    dp[0][0]=1;
    for(int i=1;i<=n;i++) cin>>blo[i],sum+=blo[i];
    if(n%2==0) peo=n/2;
    else peo=(n+1)/2;//最多选这么多人
    for(int i=1;i<=n;i++){
        for(int j=peo;j>=1;j--){
            for(int k=sum;k>=blo[i];k--){
                if(dp[j-1][k-blo[i]]) dp[j][k]=1;
            }
        }
    }
    int pri;
    if(sum%2==0){
        pri=sum/2;
        int bes=0;
        for(int i=pri;i<=sum;i++){
            if(dp[peo][i]==1){
                bes=i;
                break;
            }
        }
        for(int i=pri;i>=1;i--){
            if(dp[peo][i]==1){
                if(bes<sum-i){
                    cout<<sum-bes<<" "<<bes;
                    return 0;
                }
                else{
                    cout<<i<<" "<<sum-i;
                    return 0;
                }
            }
        }
        cout<<min(bes,sum-bes)<<' '<<max(bes,sum-bes);//下半没解 用上半的
    }
    else{
        pri=(sum+1)/2;
        int bes=0;
        for(int i=pri;i<=sum;i++){
            if(dp[peo][i]==1){
                bes=i;
                break;
            }
        }
        for(int i=pri;i>=1;i--){
            if(dp[peo][i]==1){
                if(bes<sum-i){
                    cout<<min(bes,sum-bes)<<" "<<max(bes,sum-bes);
                    return 0;
                }
                else{
                    cout<<min(i,sum-i)<<" "<<max(i,sum-i);
                    return 0;
                }
            }
        }
        cout<<min(bes,sum-bes)<<' '<<max(bes,sum-bes);//下半没解 用上半的
    }
    return 0;
}