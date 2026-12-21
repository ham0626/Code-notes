#include<bits/stdc++.h>
using namespace std;
int n,t,q;
int ch[3000005][75];//序号 字母
int cnt[3000005];//出现次数
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t;
    int tot=0;//编号
    while(t--){
        cin>>n>>q;
        memset(ch[0],0,sizeof(ch[0]));//只清零第一行
        for(int i=1;i<=n;i++){
            string m;//模式
            cin>>m;
            int len=m.size();
            m=" "+m;
            int pre=0;
            for(int j=1;j<=len;j++){
                if(ch[pre][m[j]-'0']==0) 
                    ch[pre][m[j]-'0']=++tot;
                pre=ch[pre][m[j]-'0'];
                cnt[pre]++;
            }
        }
        int pre=0;
        while(q--){
            string s;//查询(前缀)
            cin>>s;
            int len=s.size();
            s=" "+s;
            pre=0;
            int flag=0;
            for(int i=1;i<=len;i++){
                if(ch[pre][s[i]-'0']==0){
                    flag=1;
                    break;
                }
                pre=ch[pre][s[i]-'0'];
            }
            if(flag==1) cout<<"0"<<'\n';
            else cout<<cnt[pre]<<'\n';
        }
    }
    return 0;
}