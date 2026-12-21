#include<bits/stdc++.h>
using namespace std;
int n;
int ch[1000005][30];
vector<int> be[1000005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int cnt=1;
    int tot=0;
    while(n--){
        int l;
        cin>>l;
        string t;
        for(int i=1;i<=l;i++){
            cin>>t;
            int len;
            len=t.size();
            t=" "+t;
            int pre=0;
            for(int i=1;i<=len;i++){
                if(ch[pre][t[i]-'a']==0)
                    ch[pre][t[i]-'a']=++tot;
                pre=ch[pre][t[i]-'a'];
                if(be[pre].empty()&&i==len)
                    be[pre].push_back(cnt);
                else if(!be[pre].empty()&&i==len){
                    if(cnt!=be[pre].back())
                    be[pre].push_back(cnt);
                }
            }
        }
        cnt++;
    }
    int m;
    cin>>m;
    for(int i=1;i<=m;i++){
        string w;
        cin>>w;
        int lw=w.size();
        w=" "+w;
        int pre=0;
        for(int j=1;j<=lw;j++){
            if(ch[pre][w[j]-'a']==0) break;
            pre=ch[pre][w[j]-'a'];
            if(j==lw){
                for(int k=0;k<be[pre].size();k++)
                cout<<be[pre][k]<<" ";
            }
        }
        cout<<'\n';
    }
    cout<<'\n';
    return 0;
}