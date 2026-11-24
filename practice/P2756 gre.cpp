#include<bits/stdc++.h>
using namespace std;
int n,m;
int match[105];
int vis[105];//外籍有没有访问过
struct Node{
    int f,b;
}po[105];
vector<int> fore[105];//外籍的能和哪些配合 下标是外籍序号
bool dfs(int u){//外籍序号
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
bool comp(Node x,Node y){
    return x.f<y.f;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>m>>n;
    int u,v;
    while(cin>>u>>v){
        if(u==-1&&v==-1) break;
        fore[u].push_back(v);
    }
    int ans=0;
    int num=1;
    for(int i=1;i<=m;i++){
        memset(vis,0,sizeof(vis));
        if(dfs(i)==true)
            ans++;
    }
    cout<<ans<<'\n';
    for(int i=m+1;i<=n;i++){//英国
        if(match[i]!=0){
            po[num].f=match[i];
            po[num].b=i;
            num++;
        }
    }
    sort(po+1,po+num,comp);
    for(int i=1;i<num;i++)
        cout<<po[i].f<<" "<<po[i].b<<'\n';
    return 0;
}