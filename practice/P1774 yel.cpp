#include<bits/stdc++.h>
using namespace std;
int n;
long long ori[500005],num[500005];
int rnk[500005];//下标和ori对齐
int tree[500005];//下标是名次
//逆序对数=操作次数
//暴力:对每个位置查他前面有多少能和他形成逆序对
//前面已经出现过哪些值、各出现几次
//lowbit是最低位那个1所代表的数值
//1 :1 lowbit:2的0次方=1 管1个数
//2 :10 lowbit:2的1次方=2 管2个数
//4 :100 lowbit:2的2次方=4 管4个数
void add(int x,int w){
    while(x<=n){
        tree[x]+=w;
        x+=x&-x;//单点加
    }
}
int query(int x){
    int s=0;
    while(x>0){
        s+=tree[x];
        x-=x&-x;//查询
    }
    return s;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>ori[i],num[i]=ori[i];
    sort(num+1,num+n+1);//只负责赋值
    for(int i=1;i<=n;i++)
        rnk[i]=lower_bound(num+1,num+1+n,ori[i])-num;
    long long ans=0;//计算逆序对
    for(int i=1;i<=n;i++){
        int r=rnk[i];//当前数排名
        ans+=(i-1)-query(r);//减去排名比r小的
        add(r,1);//可以在下一次查到
    }
    cout<<ans;
    return 0;
}