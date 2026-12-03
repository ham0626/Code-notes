#include<bits/stdc++.h>
using namespace std;
int n;
bool vis[5005];
double dis[5005];
//每个点到当前成树的点的最小值
struct Node{
    double x,y;
}po[5005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++){
        double x,y;
        cin>>x>>y;
        po[i].x=x,po[i].y=y;
    }
    double sum=0;
    vis[1]=true;
    for(int i=2;i<=n;i++) dis[i]=sqrt((po[i].x-po[1].x)*(po[i].x-po[1].x)+(po[i].y-po[1].y)*(po[i].y-po[1].y));
    int flag=1;
    while(flag==1){
        double minn=1e18;
        int id=0;
        flag=0;
        for(int i=2;i<=n;i++){
            //找所有没有选的点中离树最近的
            if(vis[i]==true) continue;
            if(dis[i]<minn){
                minn=min(minn,dis[i]);
                id=i;
            }
        }
        sum+=minn;
        //跑完所有树外的点 minn就是某个最近的点离树的距离
        //用选出的点更新剩下树外的点
        vis[id]=true;
        for(int i=1;i<=n;i++){
            if(vis[i]==false)
            dis[i]=min(dis[i],sqrt((po[i].x-po[id].x)*(po[i].x-po[id].x)+(po[i].y-po[id].y)*(po[i].y-po[id].y)));
        }
        for(int i=1;i<=n;i++){
            if(vis[i]==false){
                flag=1;
                break;
            }
        }
    }
    cout<<fixed<<setprecision(2)<<sum;
    return 0;
}