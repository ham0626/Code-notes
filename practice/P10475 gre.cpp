#include<bits/stdc++.h>
using namespace std;
//真前后缀--真子集(不等于本身)
//broder的所有保持前后缀相等时前后缀的长度
//l-nxt[l]最短的周期
//nxt:失配后跳转到哪一位/border的长度
//第一个周期是包含了前缀的 然后前缀和后缀长度相同 所以全长等于周期+后缀长
int r,c;
int nxt[10005][80],hh[10005],ll[10005];
char mapp[10005][80];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>r>>c;
    for(int i=1;i<=r;i++)
        for(int j=1;j<=c;j++)
        cin>>mapp[i][j];
    int pre=0;
    int minh=0x3f,minl=0x3f;
    for(int i=1;i<=r;i++){//行处理
        pre=0;
        for(int j=2;j<=c;j++){
        while(pre>0&&mapp[i][j]!=mapp[i][pre+1]) pre=nxt[i][pre];
        if(mapp[i][j]==mapp[i][pre+1]) pre++;
        nxt[i][j]=pre;
        }
    }
    for(int i=1;i<=r;i++){
        int tmp=nxt[i][c];
        while(tmp){
            hh[c-tmp]++;
            tmp=nxt[i][tmp];
            hh[c]++;
        }
    }
    memset(nxt,0,sizeof(nxt));
    for(int i=1;i<=c;i++){//列处理
        pre=0;
        for(int j=2;j<=r;j++){
        while(pre>0&&mapp[j][i]!=mapp[pre+1][i]) pre=nxt[pre][i];
        if(mapp[j][i]==mapp[pre+1][i]) pre++;
        nxt[j][i]=pre;
        }
    }
    for(int i=1;i<=c;i++){
        int tmp=nxt[r][i];
        while(tmp){
            ll[r-tmp]++;
            tmp=nxt[tmp][i];
            ll[r]++;
        }
    }
    int h,l;
    for(int i=1;i<=c;i++){
        if(hh[i]==r){
            h=i;
            break;
        }
    }
    for(int i=1;i<=r;i++){
        if(ll[i]==c){
            l=i;
            break;
        }
    }
    cout<<l*h;
    return 0;
}