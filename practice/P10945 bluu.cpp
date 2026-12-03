#include<bits/stdc++.h>
using namespace std;
int t,m,n;
int cnth=1,cntl=1;
char mapp[55][55];
int mapph[55][55],mappl[55][55];
int match[3005];//下标是列
bool vis[3005];
vector<int> mat[3005];//下标是行
bool dfs(int u){//行下标
    for(int i=0;i<mat[u].size();i++){
        int v=mat[u][i];
        if(vis[v]==true) continue;
        vis[v]=true;
        if(match[v]==0||dfs(match[v])==true){
            match[v]=u;
            return true;
        }
    }
    return false;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t;
    int sum=0;
    while(t--){
        sum++;
        cin>>m>>n;
        cnth=0,cntl=0;
        for(int i=1;i<=3004;i++) 
            mat[i].clear();
        memset(match,0,sizeof(match));
        memset(mapp,0,sizeof(mapp));
        memset(vis,0,sizeof(vis));
        memset(mapph,0,sizeof(mapph));
        memset(mappl,0,sizeof(mappl));
        for(int i=1;i<=m;i++)
            for(int j=1;j<=n;j++)
                cin>>mapp[i][j];
        cntl=1,cnth=1;
        for(int i=1;i<=m;i++){
            for(int j=1;j<=n;j++){
                if(mapp[i][j]=='#'||mapph[i][j]!=0)
                    continue;//墙或者赋值过
                else{
                    mapph[i][j]=cnth;
                    for(int k=j+1;k<=n;k++){
                        if(mapp[i][k]=='#') break;
                        else mapph[i][k]=cnth;
                    }
                    cnth++;
                }
            }
        }
        for(int i=1;i<=m;i++){
            for(int j=1;j<=n;j++){
                if(mapp[i][j]=='#'||mappl[i][j]!=0)
                    continue;//墙或者赋值过
                else{
                    mappl[i][j]=cntl;
                    for(int k=i+1;k<=m;k++){
                        if(mapp[k][j]=='#') break;
                        else mappl[k][j]=cntl;
                    }
                    cntl++;
                }
            }
        }
        for(int i=1;i<=m;i++){
            for(int j=1;j<=n;j++){
                if(mapp[i][j]=='o')
                mat[mapph[i][j]].push_back(mappl[i][j]);
            }
        }
        int ans=0;
        for(int i=1;i<cnth;i++){
            memset(vis,0,sizeof(vis));
            if(dfs(i)==true) ans++;
        }
        cout<<"Case :"<<sum<<'\n';
        cout<<ans<<'\n';
    }
    return 0;
}