#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e6+5;
string s1,s2;
int l1,l2;
int nxt[MAXN];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>s1>>s2;
    l1=s1.size(),l2=s2.size();
    s1=" "+s1,s2=" "+s2;
    int pre=0;
    for(int i=2;i<=l2;i++){//从2开始
        while(pre>0&&s2[pre+1]!=s2[i]) pre=nxt[pre];
        if(s2[pre+1]==s2[i]) pre++;
        nxt[i]=pre;
    }
    int top=0;
    for(int i=1;i<=l1;i++){
        while(top>0&&s2[top+1]!=s1[i]) top=nxt[top];//回到nxt
        if(s2[top+1]==s1[i]) top++;
        if(top==l2){//一段匹配完成
            top=nxt[top];//不能重置
            cout<<i-l2+1<<'\n';
        }
    }
    for(int i=1;i<=l2;i++) cout<<nxt[i]<<" ";
    return 0;
}