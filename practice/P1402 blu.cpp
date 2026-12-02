#include<bits/stdc++.h>
using namespace std;
int n,p,q;
int head[550];
//源点1
//房间51~150
//旅客入151~250(出入间连1)
//旅客出251~350
//菜351~450
//汇点500
int dep[550],cur[550];
queue<int> qu;
struct Node{
    int fro,to,nxt,val;
}edge[400005];
bool bfs(){
    for(int i=1;i<=520;i++) dep[i]=-1;
    dep[1]=0;
    qu.push(1);
    while(!qu.empty()){
        int u=qu.front();
        qu.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(w>0&&dep[v]==-1){
                dep[v]=dep[u]+1;
                qu.push(v);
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
    cin>>n>>p>>q;
    int cnt=2;
    for(int i=1;i<=n;i++){
        edge[cnt].fro=i+150,edge[cnt].to=i+250,edge[cnt].val=1;
        edge[cnt].nxt=head[i+150];
        head[i+150]=cnt;
        cnt++;
        edge[cnt].fro=i+250,edge[cnt].to=i+150;
        edge[cnt].nxt=head[i+250];
        head[i+250]=cnt;
        cnt++;
    }
    for(int i=1;i<=n;i++){//客入+150
        for(int j=1;j<=p;j++){//房间+50
            int op;
            cin>>op;
            if(op==1){
                edge[cnt].fro=j+50,edge[cnt].to=i+150,edge[cnt].val=1;
                edge[cnt].nxt=head[j+50];
                head[j+50]=cnt;
                cnt++;
                edge[cnt].fro=i+150,edge[cnt].to=j+50;
                edge[cnt].nxt=head[i+150];
                head[i+150]=cnt;
                cnt++;
            }
        }
    }
    for(int i=1;i<=n;i++){//客出+250
        for(int j=1;j<=p;j++){//菜+350
            int op;
            cin>>op;
            if(op==1){
                edge[cnt].fro=i+250,edge[cnt].to=j+350,edge[cnt].val=1;
                edge[cnt].nxt=head[i+250];
                head[i+250]=cnt;
                cnt++;
                edge[cnt].fro=j+350,edge[cnt].to=i+250;
                edge[cnt].nxt=head[j+350];
                head[j+350]=cnt;
                cnt++;
            }
        }
    }
    for(int i=1;i<=p;i++){//源点到房间
        edge[cnt].fro=1,edge[cnt].to=i+50,edge[cnt].val=1;
        edge[cnt].nxt=head[1];
        head[1]=cnt;
        cnt++;
        edge[cnt].fro=i+50,edge[cnt].to=1;
        edge[cnt].nxt=head[i+50];
        head[i+50]=cnt;
        cnt++;
    }
    for(int i=1;i<=q;i++){//菜到汇点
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