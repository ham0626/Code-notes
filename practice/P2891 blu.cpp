#include<bits/stdc++.h>
using namespace std;
int n,f,d;
int head[550];
//源点1
//食物51~150
//牛入151~250(出入间连1)
//牛出251~350
//饮料351~450
//汇点500
int dep[550],cur[550];
queue<int> q;
struct Node{
    int fro,to,nxt,val;
}edge[400005];
bool bfs(){
    for(int i=1;i<=520;i++) dep[i]=-1;
    dep[1]=0;
    q.push(1);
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
    if(dep[500]!=-1) return true;
    else return false;
}
int dfs(int u,int r){//剩余流量
    if(u==500) return r;
    for(int i=cur[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        int w=edge[i].val;
        if(w>0&&dep[v]==dep[u]+1){
            int d=dfs(v,min(r,w));
            if(d>0){//剪枝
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
    cin>>n>>f>>d;
    int cnt=2;
    for(int i=1;i<=n;i++){
        int ff,dd;
        cin>>ff>>dd;
        //牛入牛出
        edge[cnt].fro=i+150,edge[cnt].to=i+250,edge[cnt].val=1;
        edge[cnt].nxt=head[i+150];
        head[i+150]=cnt;
        cnt++;
        edge[cnt].fro=i+250,edge[cnt].to=i+150;
        edge[cnt].nxt=head[i+250];
        head[i+250]=cnt;
        cnt++;
        for(int j=1;j<=ff;j++){//食物
            int x;
            cin>>x;
            //食物到牛入
            edge[cnt].fro=x+50,edge[cnt].to=i+150,edge[cnt].val=1;
            edge[cnt].nxt=head[x+50];
            head[x+50]=cnt;
            cnt++;
            edge[cnt].fro=i+150,edge[cnt].to=x+50;
            edge[cnt].nxt=head[i+150];
            head[i+150]=cnt;
            cnt++;
        }
        for(int j=1;j<=dd;j++){//饮料
            int x;
            cin>>x;
            //饮料到汇点
            //牛出到饮料
            edge[cnt].fro=i+250,edge[cnt].to=x+350,edge[cnt].val=1;
            edge[cnt].nxt=head[i+250];
            head[i+250]=cnt;
            cnt++;
            edge[cnt].fro=x+350,edge[cnt].to=i+250;
            edge[cnt].nxt=head[x+350];
            head[x+350]=cnt;
            cnt++;
        }
    }
    for(int i=1;i<=f;i++){//源点到食物
        edge[cnt].fro=1,edge[cnt].to=i+50,edge[cnt].val=1;
        edge[cnt].nxt=head[1];
        head[1]=cnt;
        cnt++;
        edge[cnt].fro=i+50,edge[cnt].to=1;
        edge[cnt].nxt=head[i+50];
        head[i+50]=cnt;
        cnt++;
    }
    for(int i=1;i<=d;i++){//饮料到汇点
        edge[cnt].fro=i+350,edge[cnt].to=500,edge[cnt].val=1;
        edge[cnt].nxt=head[i+350];
        head[i+350]=cnt;
        cnt++;
        edge[cnt].fro=500,edge[cnt].to=i+350;
        edge[cnt].nxt=head[500];
        head[500]=cnt;
        cnt++;
    }
    long long ans=0;
    while(bfs()){
        long long r=0;
        for(int i=1;i<=520;i++) cur[i]=head[i];
        while(r=dfs(1,1e9)) ans+=r;
    }
    cout<<ans;
    return 0;
}