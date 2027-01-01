#include<bits/stdc++.h>
using namespace std;
int n,ans;
int cov[25][25],used[25];
string s[25];
string t;
void dfs(int u,int len){
    ans=max(ans,len);
    for(int i=1;i<=n;i++){
        if(used[i]>=2) continue;
        if(cov[u][i]>0){
            used[i]++;
            dfs(i,len+s[i].size()-cov[u][i]);
            used[i]--;//回溯
        }
    }
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>s[i];
    cin>>t;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            int l1=s[i].size(),l2=s[j].size();
            int lm=min(l1,l2);
            for(int k=1;k<lm;k++){ 
            if(s[i].substr(l1-k)==s[j].substr(0,k)){
                cov[i][j]=k;//substr(n)长度为n的后缀
                break; 
                }
            }
        }
    }  
    for(int i=1;i<=n;i++)
    if(s[i][0]==t[0]){
        used[i]++;
        dfs(i,s[i].size());
        used[i]--;
    }
    cout<<ans;
    return 0;
}