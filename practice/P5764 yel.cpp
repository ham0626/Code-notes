#include<bits/stdc++.h>
using namespace std;
int n,m,a,b,c,d,e;
int cnt=1;
int head[50005];
int dis[50005][6];
struct Node{
    int fro,to,nxt,val;
}edge[200005];
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=w;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
void dij(int s,int num){
    int tmp[50005];
    memset(tmp,0x3f3f3f3f,sizeof(tmp));
    tmp[s]=0;
    priority_queue<pair<int,int>> q;
    q.push({-tmp[s],s});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(tmp[v]>tmp[u]+w){
                tmp[v]=tmp[u]+w;
                q.push({-tmp[v],v});
            }
        }
    }
    for(int i=1;i<=n;i++) dis[i][num]=tmp[i];
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    cin>>a>>b>>c>>d>>e;
    for(int i=1;i<=m;i++){
        int x,y,t;
        cin>>x>>y>>t;
        add(x,y,t);
    }
    dij(1,0);
    dij(a,1);
    dij(b,2);
    dij(c,3);
    dij(d,4);
    dij(e,5);
    //排序
    int rel[6]={0,a,b,c,d,e}; 
    int p[5]={1,2,3,4,5};
    long long ans=1e18;
    do{
    long long sum=dis[rel[p[0]]][0];// 从 1 出发到第一个
    for(int i=1;i<5;i++)
        sum+=dis[rel[p[i]]][p[i-1]]; //上一个亲戚 → 下一个
        ans=min(ans,sum);
    }while(next_permutation(p,p+5));//排序
    cout<<ans;
    return 0;
}