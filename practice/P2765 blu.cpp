#include<bits/stdc++.h>
using namespace std;
int n;
//最小路径覆盖=n-二分图最大匹配
//球入->球出
int match[2005],nxt[2005];
vector<int> mat[2005];//球序号
bool vis[2005];
vector<int> num[2005];
bool dfs(int u){
    for(int i=0;i<mat[u].size();i++){
        int v=mat[u][i];
        if(vis[v]==true) continue;
        vis[v]=true;
        if(match[v]==0||dfs(match[v])){
            match[v]=u;
            return true;
        }
    }
    return false;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    int ans=0;
    int sum=0;
    for(int i=1;i<=2000;i++){
        for(int j=1;j<i;j++){
            int k=i+j;
            int flag=0;
            for(int p=2;p*p<=k;p++){
                if(k==p*p){
                    flag=1;
                    break;
                }
            }
            if(flag==1) mat[j].push_back(i);
        }
        ans=0;
        memset(match,0,sizeof(match));
        for(int x=1;x<=i;x++){
            memset(vis,0,sizeof(vis));
            if(dfs(x)) ans++;
        }
        if(i-ans>n){
            sum=i-1;
            break;
        }
    }
    cout<<sum<<'\n';
    for(int i=1;i<=sum;i++){
        if(match[i]==0) continue;
        nxt[match[i]]=i;
    }
    for(int i=1;i<=sum;i++){
        if(match[i]!=0) continue;
        for(int j=i;j;j=nxt[j]){
            cout<<j<<" ";
        }
        cout<<'\n';
    }
    return 0;
}