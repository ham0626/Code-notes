#include<bits/stdc++.h>
using namespace std;
int r,c,d;
int cnt=2;
int head[1005],dep[1005],cur[1005];
int maap[25][25];
char mapp[25][25];
//源点0
//初始有蜥蜴的入点 
//石柱入:(i-1)*c+j 1~440
//边权:高度
//石柱出 r*c+(i-1)*c+j 501~
//汇点1000
struct Node{
    int fro,to,nxt,val;
}edge[200005];
queue<int> q;
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
bool bfs(){
    for(int i=0;i<=1004;i++) dep[i]=-1;
    dep[0]=0;
    q.push(0);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(w>0&&dep[v]==-1){
                dep[v]=dep[u]+1;
                q.push(v);
            }
        }
    }
    if(dep[1000]==-1) return false;
    else return true;
}
int dfs(int u,int r){
    if(u==1000) return r;
    for(int i=cur[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        int w=edge[i].val;
        if(w>0&&dep[v]==dep[u]+1){
            int d=dfs(v,min(r,w));
            if(d>0){
                edge[i].val=w-d;
                edge[i^1].val+=d;
                return d;
            }
        }
        cur[u]=edge[i].nxt;
    }
    return 0;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>r>>c>>d;
    for(int i=1;i<=r;i++){
        for(int j=1;j<=c;j++){
            char cc; 
            cin>>cc; 
            maap[i][j]=cc-'0';
            if(i<=d||i+d>r||j<=d||j+d>c){
                //能到边界外
                add(r*c+(i-1)*c+j,1000,0x3f);
            }
            if(maap[i][j]!=0)//石柱入 石柱出
                add((i-1)*c+j,r*c+(i-1)*c+j,maap[i][j]);
        }
    }
    int sum=0;
    for(int i=1;i<=r;i++){
        for(int j=1;j<=c;j++){
            cin>>mapp[i][j];
            if(mapp[i][j]=='L'){//源点到蜥蜴
                add(0,(i-1)*c+j,1);
                sum++;
            }
        }
    }
    for(int i=1;i<=r;i++){
        for(int j=1;j<=c;j++){
            for(int k=i-d;k<=i+d;k++){
                for(int x=j-d;x<=j+d;x++){
                    if(k<1||k>r||x<1||x>c) continue;
                    if(k==i&&x==j) continue;
                    if(maap[k][x]==0) continue;
                    if((i-k)*(i-k)+(j-x)*(j-x)>d*d) continue;
                    add(r*c+(i-1)*c+j,(k-1)*c+x,0x3f);
                }
            }
        }
    }
    int ans=0;
    while(bfs()){
        int r;
        for(int i=0;i<=1000;i++) cur[i]=head[i];
        while(r=dfs(0,0x3f)) ans+=r;
    }
    cout<<sum-ans;
    return 0;
}