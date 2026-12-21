#include<bits/stdc++.h>
using namespace std;
int n;
int ch[3500005][2];
int cnt[3500005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int tot=0;//全局共用
    int ans=0;
    for(int i=1;i<=n;i++){
        int a;
        cin>>a;
        int best=0;
        int pre=0;
        for(int i=30;i>=0;i--){
            int c=(a>>i)&1;//每位处理
            if(ch[pre][c^1]==0){//走到头了
                pre=ch[pre][c];
            }
            else{
                pre=ch[pre][c^1];//更新位置
                best+=1<<i;
            }
        }
        ans=max(ans,best);
        pre=0;
        for(int i=30;i>=0;i--){//高位权重大 先处理
            int c=(a>>i)&1;//每位处理
            if(ch[pre][c]==0) ch[pre][c]=++tot;
            pre=ch[pre][c];//有可能没更新tot
            cnt[pre]++;
        }
    }
    cout<<ans;
    return 0;
}