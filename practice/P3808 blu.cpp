#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e6+5;
int n;
int fail[MAXN],ch[MAXN][26],cnt[MAXN];
bool vis[MAXN];
string t,s;//文本
queue<int> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int tot=0;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>s;
        int len=s.size();
        s=" "+s;
        int pre=0;
        for(int i=1;i<=len;i++){
            if(ch[pre][s[i]-'a']==0) ch[pre][s[i]-'a']=++tot;
            pre=ch[pre][s[i]-'a'];
        }
        cnt[pre]++;
    }
    for(int i=0;i<=25;i++){
        int v=ch[0][i];
        if(v!=0) q.push(v);//有
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=0;i<26;i++){
            int v=ch[u][i];
            if(v!=0){
                fail[v]=ch[fail[u]][i];
                q.push(v);
            }
            else  ch[u][i]=ch[fail[u]][i];
        }
    }
    cin>>t;
    int l=t.size();
    t=" "+t;
    int pre=0,sum=0;
    for(int i=1;i<=l;i++){
        pre=ch[pre][t[i]-'a'];
        for(int j=pre;j;j=fail[j]){
            if(vis[j]==true) break;
            vis[j]=true;
            sum+=cnt[j];//把前面的都加
        }
    }
    cout<<sum;
    return 0;
}