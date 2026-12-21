#include<bits/stdc++.h>
using namespace std;
int n,p,k;
int cnt=1;
int head[1005],dis[1005];
struct Node{
    int fro,to,nxt,val;
}edge[20005];
priority_queue<pair<int,int>> q;
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=w;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
}
bool check(int mid){
    memset(dis,0x3f,sizeof(dis));
    dis[1]=0;
    q.push({-dis[1],1});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=0;
            if(edge[i].val>mid) w=1;
            if(dis[v]>dis[u]+w){
                dis[v]=dis[u]+w;
                q.push({-dis[v],v});
            }
        }
    }
    if(dis[n]==0x3f3f3f3f||dis[n]>k) return false;
    else return true;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>p>>k;
    for(int i=1;i<=p;i++){
        int a,b,l;
        cin>>a>>b>>l;
        add(a,b,l);
    }
    int l=0,r=1000000;
    if(!check(1000000)){
        cout<<"-1"; 
        return 0; 
    }
    while(l<=r){
        int mid=(l+r)/2;
        if(check(mid)) r=mid-1;
        else l=mid+1;
    }
    cout<<l;
    return 0;
}