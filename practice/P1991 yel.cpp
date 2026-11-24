#include<bits/stdc++.h>
using namespace std;
int s,p;
int fa[505];
int xx[505],yy[505];
double mapp[505][505];
struct Node{
    int fro,to,nxt,val;
}edge[10005];
struct po{
    int u,v;
    double dis;
}poi[250005];
int find(int x){
    if(fa[x]==x) return fa[x];
    else return fa[x]=find(fa[x]);
}
bool comp(po x,po y){
    return x.dis<y.dis;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(mapp,0x3f3f3f3f,sizeof(mapp));
    cin>>s>>p;
    int cnt=1;
    for(int i=1;i<=p;i++) fa[i]=i;
    for(int i=1;i<=p;i++){
        cin>>xx[cnt]>>yy[cnt];
        cnt++;
    }
    for(int i=1;i<=cnt;i++){
        for(int j=1;j<i;j++){
            mapp[j][i]=sqrt((xx[i]-xx[j])*(xx[i]-xx[j])+(yy[i]-yy[j])*(yy[i]-yy[j]));
            mapp[i][j]=mapp[j][i];
        }
    }
    int num=1;
    for(int i=1;i<=p;i++){
        for(int j=1;j<i;j++){
            if(mapp[i][j]!=0x3f3f3f3f){
            poi[num].u=i,poi[num].v=j;
            poi[num].dis=mapp[i][j];
            num++;
            }
        }
    }
    sort(poi+1,poi+num,comp);
    //最开始有p块 要合成到只有s块就行
    //一块一个卫星
    //所以要从小找第p-s小的边
    //要找到最大值最小的地方
    double ans=0.0;
    int res=0;
    for(int i=1;i<num;i++){
        int uu=poi[i].u;
        int vv=poi[i].v;
        if(find(uu)!=find(vv)){
            fa[find(uu)]=find(vv);
            res++;
            ans=poi[i].dis;
        }
        if(res==p-s) break;
    }
    cout<<fixed<<setprecision(2)<<ans;
    return 0;
}