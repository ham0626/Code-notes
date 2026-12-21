#include<bits/stdc++.h>
using namespace std;
int n,m;
int ch[1000005][30];
int cnt[1000005];//nxt是kmp(找位置)
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int tot=0;
    for(int i=1;i<=n;i++){
        string t;
        cin>>t;
        int len=t.size();
        t=" "+t;
        int pre=0;
        for(int j=1;j<=len;j++){
            if(ch[pre][t[j]-'a']==0) 
                ch[pre][t[j]-'a']=++tot;
            pre=ch[pre][t[j]-'a'];
            if(j==len) cnt[pre]++;//当前节点
            //只在每个串结束的时候加
            //有多少个串把这个当前缀
        }
    }
    for(int i=1;i<=m;i++){
        string t;
        cin>>t;
        int len=t.size();
        t=" "+t;
        int pre=0;
        int ans=0;
        for(int j=1;j<=len;j++){
            if(ch[pre][t[j]-'a']==0)
                break;
            pre=ch[pre][t[j]-'a'];
            ans+=cnt[pre];
        }
        cout<<ans<<'\n';
    }
    return 0;
}