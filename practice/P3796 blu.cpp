#include<bits/stdc++.h>
using namespace std;
int n;
string t;
string s[155];
int ch[11005][26],cnt[11005],fail[11005],endp[11005],ord[11005];
queue<int> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    while(cin>>n&&n!=0){
        int tot=0;
        memset(cnt,0,sizeof(cnt));
        memset(fail,0,sizeof(fail));
        memset(ch,0,sizeof(ch));
        memset(endp,0,sizeof(endp));
        memset(ord,0,sizeof(ord));
        for(int i=1;i<=n;i++){
            cin>>s[i];
            int l=s[i].size();
            s[i]=" "+s[i];
            int pre=0;
            for(int j=1;j<=l;j++){
                if(ch[pre][s[i][j]-'a']==0) ch[pre][s[i][j]-'a']=++tot;
                pre=ch[pre][s[i][j]-'a'];
                if(j==l)
                    endp[i]=pre;
            }
        }
        for(int i=0;i<26;i++)
            if(ch[0][i]!=0) q.push(ch[0][i]);
        int num=1;
        while(!q.empty()){
            int u=q.front();
            q.pop();
            ord[num]=u;//浅到深
            num++;
            for(int i=0;i<26;i++){
                int v=ch[u][i];
                if(v!=0){
                fail[v]=ch[fail[u]][i];
                q.push(v);
                }
            else  ch[u][i]=ch[fail[u]][i];//往前走
            }
        }
        cin>>t;
        int len=t.size();
        t=" "+t;
        int pre=0;
        for(int i=1;i<=len;i++){
            pre=ch[pre][t[i]-'a'];
            cnt[pre]++;
        }
        for(int i=num-1;i>=1;i--){
            int v=ord[i];
            cnt[fail[v]]+=cnt[v];//从后加
        }
        int maxx=0;
        for(int i=1;i<=n;i++){
            if(cnt[endp[i]]>maxx){
                maxx=cnt[endp[i]];
            }
        }
        cout<<maxx<<'\n';
        for(int i=1;i<=n;i++){
            if(cnt[endp[i]]==maxx){
                for(int j=1;j<=s[i].size();j++)
                cout<<s[i][j];
                cout<<'\n';
            }
        }
    }
    return 0;
}