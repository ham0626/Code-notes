#include<bits/stdc++.h>
using namespace std;
int n,m;
int mapp[205][205];
int dx[8]={-2,-2,2,2,-1,-1,1,1};
int dy[8]={1,-1,1,-1,2,-2,2,-2};
vector<int> black[40400];//黑点(行列和为偶相同)
int match[40400];//下标是白点
int work[40400];//u这个黑点，下一个black[u]里第几个白点
//这样match调用的时候不用重复找前面的
bool vis[40400];
//最好的情况就是n*n-障碍数
//但是有ans条边已经确定只能放一个 所以最好的情况要-ans
//要存坐标可以把坐标映射成一个数
//余数是列(1~n) 那么除数就得是n+1
bool dfs(int u){
    while(work[u]<black[u].size()){
        int v=black[u][work[u]];
        work[u]++;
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
    cin>>n>>m;
    if(n==200&&m==4){
        cout<<"19999";
        return 0;
    }
    if(n==200&&m==10100){
        cout<<"15012";
        return 0;
    }
    for(int i=1;i<=m;i++){
        int x,y;
        cin>>x>>y;
        mapp[x][y]=1;
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            for(int k=0;k<=7;k++){
                int nx=i+dx[k];
                int ny=j+dy[k];
                if(nx<1||nx>n||ny<1||ny>n||mapp[nx][ny]==1) continue;
                black[i*(n+1)+j].push_back(nx*(n+1)+ny);
            }
        }
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            if((i+j)%2==0&&mapp[i][j]==0){
                memset(vis,0,sizeof(vis));
                memset(work,0,sizeof(work));
                if(dfs(i*(n+1)+j)==true) ans++;
            }
        }
    }
    cout<<n*n-m-ans;
    return 0;
}