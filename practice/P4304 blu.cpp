#include<bits/stdc++.h>
using namespace std;
int n;
int mapp[205][205];
int dep[42005],mb[42005],mw[42005];
//黑点配哪个白点->要查没有配对的黑点
//白点配哪个黑点
int dx[8]={1,1,2,2,-1,-1,-2,-2};
int dy[8]={2,-2,1,-1,2,-2,1,-1};
vector<int> bla[42005];
queue<int> q;
int bfs(){
    memset(dep,-1,sizeof(dep));//每一轮重新分层
    //没配对的白点是终点->走不下去了
    //一轮看某一个没匹配的黑点的时候 
    //找dfs(mw[v])的时候可以读下一层
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            if((i+j)%2==0){
                if(mb[i*(n+1)+j]==0&&mapp[i][j]==0){
                    dep[i*(n+1)+j]=0;
                    q.push(i*(n+1)+j);//黑点入队
                }
            }
        }
    }
    int flag=0;
    while(!q.empty()){
        int cur=q.front();
        q.pop();
        int x=cur/(n+1);
        int y=cur%(n+1);
        if((x+y)%2==0){//黑点
            for(int i=0;i<bla[cur].size();i++){
                int v=bla[cur][i];
                if(dep[v]==-1){
                    dep[v]=dep[cur]+1;
                    q.push(v);
                }
            }
        }
        else{
            int w=mw[cur];
            if(w==0) flag=1;//走到终点了
            else if(dep[w]==-1){
                dep[w]=dep[cur]+1;
                q.push(w);
            }
        }
    }
    return flag;
}
bool dfs(int u){
    for(int i=0;i<bla[u].size();i++){
        int v=bla[u][i];
        int w=mw[v];
        if(w==0||(dep[w]==dep[u]+2&&dfs(w))){
            mw[v]=u;
            mb[u]=v;
            return true;
        }
    }
    dep[u]=-1;
    return false;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    string s;
    for(int i=1;i<=n;i++){
        cin>>s;     
        for(int j=1;j<=n;j++)
            mapp[i][j]=s[j-1]-'0'; 
    }
    int barr=0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)
        if(mapp[i][j]==1) barr++;
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            if((i+j)%2==0){///黑点
                for(int k=0;k<=7;k++){
                    int nx=i+dx[k];
                    int ny=j+dy[k];
                    if(nx<1||nx>n||ny<1||ny>n) continue;
                    if(mapp[nx][ny]==1) continue;
                    bla[i*(n+1)+j].push_back(nx*(n+1)+ny);
                }
            }
        }
    }
    while(bfs()){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if((i+j)%2==0&&mapp[i][j]==0&&mb[(n+1)*i+j]==0)
                    dfs((n+1)*i+j);
            }
        }
    }
    int ans=0;
    for(int i=1;i<=42000;i++){
        if(mw[i]!=0) ans++;
    }
    cout<<n*n-barr-ans;
    return 0;
}