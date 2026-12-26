#include<bits/stdc++.h>
using namespace std;
const int MAXN=5e5+5;
int m,n;
char mes[10005];
int ch[MAXN][2],cnt[MAXN],endd[MAXN];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>m>>n;
    int tot=0;
    while(m--){
        int l;
        cin>>l;
        for(int i=1;i<=l;i++) cin>>mes[i];
        int pre=0;
        for(int i=1;i<=l;i++){
            if(ch[pre][mes[i]-'0']==0)
                ch[pre][mes[i]-'0']=++tot;
            pre=ch[pre][mes[i]-'0'];
            cnt[pre]++;
        }
        endd[pre]++;
    }
    while(n--){
        int l;
        cin>>l;
        for(int i=1;i<=l;i++) cin>>mes[i];
        int pre=0,ans=0;
        int flag=0;
        for(int i=1;i<=l;i++){
            if(ch[pre][mes[i]-'0']==0){
                flag=1;
                break;
            }
            pre=ch[pre][mes[i]-'0'];
            ans+=endd[pre];
        }
        if(flag==0) ans+=cnt[pre]-endd[pre];//保证前缀
        cout<<ans<<'\n';
    }
    return 0;
}