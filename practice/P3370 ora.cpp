#include<bits/stdc++.h>
using namespace std;
int n;
//ASCII换编号
//每次*10
//abc
//((97+0*底数)*底数+98)*底数+99
//选大于122的质数
long long hashh[10005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++){
        string tmp;
        cin>>tmp;
        long long ans=0;
        for(int j=0;j<tmp.size();j++){
            ans=ans*131+tmp[j];
        }
        hashh[i]=ans;
    }
    sort(hashh+1,hashh+n+1);
    int sum=0;
    for(int i=1;i<=n;i++){
        if(hashh[i]!=hashh[i-1]) sum++;
    }
    cout<<sum;
    return 0;
}