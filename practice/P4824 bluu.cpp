#include<bits/stdc++.h>
using namespace std;
string s,t;
int ls,lt,top;
int nxt[1000005],posj[1000005];
char pos[1000005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>s>>t;
    ls=s.size();
    lt=t.size();
    t=" "+t;
    s=" "+s;
    int pre=0;
    for(int i=2;i<=lt;i++){
        while(pre>0&&t[pre+1]!=t[i]) pre=nxt[pre];
        if(t[pre+1]==t[i]) pre++;
        nxt[i]=pre;
    }
    pre=0;
    for(int i=1;i<=ls;i++){
        while(pre>0&&t[pre+1]!=s[i]) pre=nxt[pre];
        if(t[pre+1]==s[i]) pre++;
        pos[++top]=s[i];
        posj[top]=pre;
        if(pre==lt){
            top-=lt;
            pre=posj[top];
        }
    }
    for(int i=1;i<=top;i++) cout<<pos[i];
    return 0;
}