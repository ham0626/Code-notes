#include<bits/stdc++.h>
using namespace std;
int n,r;
int head[5005];
int dis[5005][2];//维护次短路
//次短路不能vis 一个点会经过多次
struct Node{
    int fro,to,nxt,val;
}edge[200005];
priority_queue<pair<int,int>> q1;//最短路
priority_queue<pair<int,int>> q2;//次短路
//要装距离 点号 状态(最短/次短)
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>r;
    int cnt=2;
    for(int i=1;i<=r;i++){
        int a,b,d;
        cin>>a>>b>>d;
        edge[cnt].fro=a,edge[cnt].to=b,edge[cnt].val=d;
        edge[cnt].nxt=head[a];
        head[a]=cnt;
        cnt++;
        edge[cnt].fro=b,edge[cnt].to=a,edge[cnt].val=d;
        edge[cnt].nxt=head[b];
        head[b]=cnt;
        cnt++;
    }
    memset(dis,0x3f3f3f3f,sizeof(dis));
    //0是最短路 1是次短路
    //如果能更新 0状态就更新 原来的0状态挪到1的次短路
    dis[1][0]=0;
    q1.push({-dis[1][0],1});//最短路
    //次短路由最短路而来
    while(!q1.empty()){//最短路可以推次短路 
        int cur=q1.top().second;
        int d=-q1.top().first;//距离
        q1.pop();
        if(d>dis[cur][0]) continue;//比最短路长 对最短路没用了
        //代表全部都是旧状态
        //dis[u]附近很多点可能都进队了
        //会有很多状态
        //但是如果当时传进来的距离和当前最小不匹配
        //那就说明已经有更优的进队了
        for(int i=head[cur];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(dis[v][0]>dis[cur][0]+w){//可以更新最短路
                dis[v][1]=min(dis[v][0],dis[v][1]);
                dis[v][0]=dis[cur][0]+w;//更新必须放到队列里 不然等于没更新
                q1.push({-dis[v][0],v});
                q2.push({-dis[v][1],v});
            } 
            if(dis[v][0]<dis[cur][0]+w&&dis[v][1]>dis[cur][0]+w){//更新不了最短路但是次短路可以更新
                dis[v][1]=dis[cur][0]+w;//但是次短路的值还没有最终确定 不能用dis[cur][0]
                q2.push({-dis[v][1],v});
            }
        }
    }
    while(!q2.empty()){//次短路不可能推出最短路
        int cur=q2.top().second;
        int d=-q2.top().first;//距离
        q2.pop();
        if(d>dis[cur][1]) continue;
        for(int i=head[cur];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(dis[v][1]>dis[cur][1]+w){//可以更新
                dis[v][1]=dis[cur][1]+w;
                q2.push({-dis[v][1],v});
            } 
        }
    }
    cout<<dis[n][1];
    return 0;
}