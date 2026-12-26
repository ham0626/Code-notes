#include<bits/stdc++.h>
using namespace std;
int m,n;
int cnt=1;
int head[505],dis[505];
struct Node{
    int fro,to,nxt;
}edge[250005];
priority_queue<pair<int,int>> q;
void add(int u,int v){
    edge[cnt].fro=u,edge[cnt].to=v;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(dis,0x3f3f3f3f,sizeof(dis));
    cin>>m>>n;
    string line;
    getline(cin,line); 
    for(int i=1;i<=m;i++){
        getline(cin,line);
        stringstream ss(line);
        int x;
        int a[505],tot=0;
        while(ss>>x) a[++tot]=x;
        for(int i=1;i<=tot;i++){
            for(int j=1;j<i;j++)
            add(a[j],a[i]);
        }   
    }
    dis[1]=0;
    q.push({-dis[1],1});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            if(dis[v]>dis[u]+1){
                dis[v]=dis[u]+1;
                q.push({-dis[v],v});
            }
        }
    }
    if(dis[n]==0x3f3f3f3f) cout<<"NO";
    else cout<<dis[n]-1;
    return 0;
}