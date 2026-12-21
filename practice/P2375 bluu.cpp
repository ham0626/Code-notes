#include<bits/stdc++.h>
using namespace std;
const int mod=1e9+7;
int n;
int nxt[1000005];//最长前后缀
int num[1000005];//前i个数有多少种同时为前/后缀的
int up[1000005][25];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    while(n--){
        string t;
        cin>>t;
        int len=t.size();
        t=" "+t;
        memset(nxt,0,sizeof(nxt));
        memset(num,0,sizeof(num));
        memset(up,0,sizeof(up));
        int pre=0;
        num[1]=1;
        for(int i=2;i<=len;i++){
            while(pre>0&&t[pre+1]!=t[i]) pre=nxt[pre];//*
            if(t[pre+1]==t[i]) pre++;
            nxt[i]=pre;
            num[i]=num[nxt[i]]+1;//自己的最长前缀的种数+1(自己的最长前缀这一种)
        }
        for(int i=1;i<=len;i++){
            up[i][0]=nxt[i];
            for(int k=1;k<=24;k++)
            up[i][k]=up[up[i][k-1]][k-1];
        }
        long long ans=1;
        for(int i=1;i<=len;i++){
            int k=nxt[i];
            for(int j=24;j>=0;j--){
                int v=up[k][j];
                if(2*v>i) k=v;
            }
            if(2*k>i) k=nxt[k];
            ans=ans*(num[k]+1)%mod;
        }
        cout<<ans<<'\n';
    }
    return 0;
}