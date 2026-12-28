#include<bits/stdc++.h>
using namespace std;
int n,m,r;
int mon[105],poi[105],tim[105];
int cnt[105][105];//预算和点数能完成多少件
int timm[105][105];//完成的时间
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(timm,0x3f3f3f3f,sizeof(timm));
    cin>>n;
    for(int i=1;i<=n;i++) cin>>mon[i]>>poi[i]>>tim[i];
    cin>>m>>r;
    timm[0][0]=0;
    for(int i=1;i<=n;i++){
        for(int j=m;j>=mon[i];j--){//预算
            for(int k=r;k>=poi[i];k--)
            if(cnt[j][k]<cnt[j-mon[i]][k-poi[i]]+1){
                cnt[j][k]=cnt[j-mon[i]][k-poi[i]]+1;
                timm[j][k]=timm[j-mon[i]][k-poi[i]]+tim[i];
            }
            else if(cnt[j][k]==cnt[j-mon[i]][k-poi[i]]+1)
            timm[j][k]=min(timm[j][k],timm[j-mon[i]][k-poi[i]]+tim[i]);
        }
    }
    int maxx=0;
    for(int i=1;i<=m;i++)
        for(int j=1;j<=r;j++)
        maxx=max(maxx,cnt[i][j]);
    int minn=0x3f3f3f3f;
    for(int i=1;i<=m;i++){
        for(int j=1;j<=r;j++){
        if(cnt[i][j]==maxx) 
        minn=min(minn,timm[i][j]);
        }
    }
    cout<<minn;
    return 0;
}