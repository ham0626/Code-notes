#include<bits/stdc++.h>
using namespace std;
int n;
int ori[30005],num[30005],rnk[30005];
int tree[30005],l[30005],r[30005];
void add(int x,int w){
    while(x<=n){//在往上跳
        tree[x]+=w;
        x+=x&-x;//单点加
    }
}
int query(int x){
    int sum=0;
    while(x>0){
        sum+=tree[x];
        x-=x&-x;
    }
    return sum;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>ori[i],num[i]=ori[i];
    sort(num+1,num+n+1);
    for(int i=1;i<=n;i++)
        rnk[i]=lower_bound(num+1,num+n+1,ori[i])-num;
    long long ans=0;
    for(int i=1;i<=n;i++){
        int rk=rnk[i];
        l[i]=query(rk-1);//它前面比它小的
        //只能看前面的
        add(rk,1);
    }
    memset(tree,0,sizeof(tree));
    for(int i=n;i>=1;i--){
        int rk=rnk[i];
        r[i]=n-i-query(rk);//它后面比他大的
        ans+=l[i]*r[i];
        add(rk,1);
    }
    cout<<ans;
    return 0;
}