#include<bits/stdc++.h>
using namespace std;
int t,n;
int mapp[205][205];
int match[205];
int vis[205];//i有没有访问过
vector<int> fore[205];//i的能和j配合 下标是i
bool dfs(int u){//i序号
    for(int i=0;i<fore[u].size();i++){
        int p=fore[u][i];//能匹配的英国飞行员
        if(vis[p]==1) continue;
        vis[p]=1;//反正走过就要标
        if(match[p]==0||dfs(match[p])){
            match[p]=u;
            return true;
        }
    }
    return false;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++) fore[i].clear();
        memset(match,0,sizeof(match));
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                cin>>mapp[i][j];
                if(mapp[i][j]!=0)
                fore[i].push_back(j);
            }
        }
        int flag=0;
        for(int i=1;i<=n;i++){
            memset(vis,0,sizeof(vis)); //
            if(dfs(i)==false){
                flag=1;
                break;
            }
        }
        if(flag==1) cout<<"No"<<'\n';
        else cout<<"Yes"<<'\n';
    }
    return 0;
}