#include<bits/stdc++.h>
using namespace std;
int n,m;
int cake[500005];
long long num[500005];
//固定右边点
//当前最大和就是减去队头的num
//最前面的最小
deque<int> cmin;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>cake[i];
        num[i]=num[i-1]+cake[i];//前缀和
    }
    long long maxx=LLONG_MIN;
    cmin.push_back(0);  
    for(int i=1;i<=n;i++){
        while(!cmin.empty()&&cmin.front()<i-m)
        cmin.pop_front();
        maxx=max(maxx,(long long)num[i]-num[cmin.front()]);
        while(!cmin.empty()&&num[cmin.back()]>=num[i])
        cmin.pop_back();
        cmin.push_back(i);
    }
    cout<<maxx;
    return 0;
}