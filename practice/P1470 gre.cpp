#include<bits/stdc++.h>
using namespace std;
string p[205];
string s;
int nxt[205][15],dp[200005];
vector<int> mat[200005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    string t;
    int cnt=1;
    while(cin>>t&&t!="."){
        p[cnt]=" "+t;
        cnt++;
    }
    string tmp;
    while(cin>>tmp) s+=tmp;
    s=" "+s;
    for(int i=1;i<cnt;i++){//处理每一个模式串的nxt 查找在主串中的位置
        int pre=0;
        for(int j=2;j<=p[i].size()-1;j++){
            while(pre>0&&p[i][pre+1]!=p[i][j]) pre=nxt[i][pre];
            if(p[i][pre+1]==p[i][j]) pre++;
            nxt[i][j]=pre;
        }
        //找模式串结尾在主串哪里出现过 记录串长度
        int top=0;
        for(int j=1;j<=s.size()-1;j++){
            while(top>0&&p[i][top+1]!=s[j]) top=nxt[i][top];
            if(p[i][top+1]==s[j]) top++;
            if(top==p[i].size()-1){
                top=nxt[i][top];
                mat[j].push_back(p[i].size()-1);
            }
        }
    }
    dp[0]=1;
    for(int i=1;i<=s.size()-1;i++){
        if(dp[i]==1) continue;
        for(int j=0;j<mat[i].size();j++){
            int l=mat[i][j];
            if(dp[i-l]==1){
                dp[i]=1;
                break;
            }
        }
    }
    for(int i=s.size()-1;i>=2;i--){
        if(dp[i]==1){
            cout<<i;
            return 0;
        }
    }
    cout<<"0";
    return 0;
}